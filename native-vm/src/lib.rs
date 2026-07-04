// eidos-vm — a NATIVE bytecode VM for Eidos, in Rust. Runs a *checked* Eidos
// program (compiled to bytecode by the toolchain) with ZERO Python at runtime.
// This is the rung of the self-hosting ladder that removes the Python dependency
// from execution: the compiler still emits bytecode today, but running it needs
// only this standalone binary.
//
// Input (stdin or argv[1]): a JSON object
//   { "chunks": { "<fn>": {"instrs": [[op, ...], ...], "params": [..]}, ... },
//     "sources": { "<src>": <value> },        // for FETCH (optional)
//     "inputs":  { "<cap>": <value> } }        // return value for input caps (optional)
// Output (stdout): { "trace": [[name, [args...]], ...] }
// Semantics mirror eidos/bytecode.py's VM exactly (differential-tested).

use std::collections::HashMap;
use std::io::Read;
use std::sync::Arc;
use std::sync::atomic::{AtomicU64, Ordering};
use std::hash::{Hash, Hasher};

// Resource limits (DoS bound). A step limit caps total instructions executed; a
// wall-clock timeout (enforced in run_doc) bounds real time. Both are generous
// by default and overridable, so a runaway/malicious program is stopped with a
// clean error instead of hanging or OOMing.
static STEPS: AtomicU64 = AtomicU64::new(0);
static MAX_STEPS: AtomicU64 = AtomicU64::new(20_000_000_000); // ~20B; override via --max-steps

// Rust-recursion depth guard. Each non-tail VM call recurses in Rust; crafted
// bytecode with deep/self-recursion could otherwise overflow the (large) thread
// stack — the one fault `catch_unwind` cannot recover. We bound active exec
// frames well below what the 1 GB VM stack holds, and turn an overflow attempt
// into a clean (catchable) error instead.
static DEPTH: AtomicU64 = AtomicU64::new(0);
const MAX_DEPTH: u64 = 50_000;
struct DepthGuard;
impl DepthGuard {
    fn enter() -> DepthGuard {
        if DEPTH.fetch_add(1, Ordering::Relaxed) >= MAX_DEPTH {
            DEPTH.fetch_sub(1, Ordering::Relaxed);
            panic!("call-depth limit exceeded ({MAX_DEPTH}) — unbounded recursion");
        }
        DepthGuard
    }
}
impl Drop for DepthGuard {
    fn drop(&mut self) { DEPTH.fetch_sub(1, Ordering::Relaxed); }
}
use im::Vector;              // persistent vector: O(1) clone, O(log n) push
use indexmap::IndexMap;      // insertion-ordered map with O(1) lookup
use serde_json::Value as J;

// ---------- runtime values ----------
#[derive(Clone, Debug)]
enum V {
    Int(i64),
    Str(String),
    Bool(bool),
    Unit,
    // Lists are persistent vectors so the compiler's functional list-building
    // (`append`/`concat`) is O(n log n), not O(n^2) via full-copy on each append.
    List(Vector<V>),
    Rec(Vec<(String, V)>),   // records: ordered fields
    // Maps preserve insertion order (like Python dicts) AND give O(1) lookup —
    // the self-hosted compiler's function-name set membership test needs this to
    // avoid O(references x functions) over a large merged program.
    Map(IndexMap<V, V>),
    Enum(String, Vec<V>),
    FnRef(String),
}

impl PartialEq for V {
    fn eq(&self, o: &V) -> bool {
        use V::*;
        match (self, o) {
            (Int(a), Int(b)) => a == b,
            (Str(a), Str(b)) => a == b,
            (Bool(a), Bool(b)) => a == b,
            (Unit, Unit) => true,
            (List(a), List(b)) => a == b,
            (Rec(a), Rec(b)) => a == b,
            (Map(a), Map(b)) => a == b,   // IndexMap == is order-insensitive (like Python dict)
            (Enum(t1, p1), Enum(t2, p2)) => t1 == t2 && p1 == p2,
            (FnRef(a), FnRef(b)) => a == b,
            _ => false,
        }
    }
}
impl Eq for V {}   // no floats/NaN — equality is total

impl Hash for V {
    fn hash<H: Hasher>(&self, st: &mut H) {
        std::mem::discriminant(self).hash(st);
        match self {
            V::Int(n) => n.hash(st),
            V::Str(s) => s.hash(st),
            V::Bool(b) => b.hash(st),
            V::Unit => {}
            V::List(xs) => { for x in xs.iter() { x.hash(st); } }
            V::Rec(fs) => { for (k, v) in fs { k.hash(st); v.hash(st); } }
            V::Map(m) => { m.len().hash(st); }   // order-insensitive (matches ==); conservative
            V::Enum(t, p) => { t.hash(st); for x in p { x.hash(st); } }
            V::FnRef(n) => n.hash(st),
        }
    }
}

impl V {
    // Python-style stringification, used by `+` when an operand isn't Int.
    fn pystr(&self) -> String {
        match self {
            V::Int(n) => n.to_string(),
            V::Str(s) => s.clone(),
            V::Bool(b) => if *b { "True".into() } else { "False".into() },
            V::Unit => "None".into(),
            V::List(xs) => {
                let parts: Vec<String> = xs.iter().map(|x| x.pyrepr()).collect();
                format!("[{}]", parts.join(", "))
            }
            V::Enum(t, p) => {
                if p.is_empty() { t.clone() }
                else {
                    let parts: Vec<String> = p.iter().map(|x| x.pyrepr()).collect();
                    format!("{}({})", t, parts.join(", "))
                }
            }
            V::Rec(_) | V::Map(_) | V::FnRef(_) => self.pyrepr(),
        }
    }
    fn pyrepr(&self) -> String {
        match self {
            V::Str(s) => format!("'{}'", s),
            other => other.pystr(),
        }
    }
    fn truthy(&self) -> bool {
        match self {
            V::Bool(b) => *b,
            V::Int(n) => *n != 0,
            V::Str(s) => !s.is_empty(),
            V::Unit => false,
            V::List(xs) => !xs.is_empty(),
            V::Map(m) => !m.is_empty(),
            V::Rec(r) => !r.is_empty(),
            _ => true,
        }
    }
    fn to_json(&self) -> J {
        match self {
            V::Int(n) => J::from(*n),
            V::Str(s) => J::from(s.clone()),
            V::Bool(b) => J::from(*b),
            V::Unit => J::Null,
            V::List(xs) => J::Array(xs.iter().map(|x| x.to_json()).collect()),
            V::Rec(fs) => {
                let mut m = serde_json::Map::new();
                for (k, v) in fs { m.insert(k.clone(), v.to_json()); }
                J::Object(m)
            }
            V::Map(es) => {
                let mut m = serde_json::Map::new();
                for (k, v) in es.iter() { m.insert(k.pystr(), v.to_json()); }
                J::Object(m)
            }
            V::Enum(t, p) => {
                let mut m = serde_json::Map::new();
                m.insert("$enum".into(), J::from(t.clone()));
                m.insert("payloads".into(), J::Array(p.iter().map(|x| x.to_json()).collect()));
                J::Object(m)
            }
            V::FnRef(n) => {
                let mut m = serde_json::Map::new();
                m.insert("$fn".into(), J::from(n.clone()));
                J::Object(m)
            }
        }
    }
}

fn json_to_v(j: &J) -> V {
    match j {
        J::Null => V::Unit,
        J::Bool(b) => V::Bool(*b),
        J::Number(n) => V::Int(n.as_i64().expect("eidos ints are i64")),
        J::String(s) => V::Str(s.clone()),
        J::Array(xs) => V::List(xs.iter().map(json_to_v).collect()),
        // (im::Vector implements FromIterator, so `.collect()` above works.)
        // A JSON object becomes a Map (string keys). PUSH literals are never
        // objects; this is used for `sources`/`inputs` (e.g. a module-source map
        // for the compiler's import resolver).
        J::Object(m) => V::Map(m.iter()
            .map(|(k, v)| (V::Str(k.clone()), json_to_v(v))).collect()),
    }
}

// ---------- instructions ----------
#[derive(Clone, Debug)]
enum Op {
    Push(V),
    Load(String),
    Store(String),
    Binop(String),
    Not,
    Jump(usize),
    JFalse(usize),
    Ret,
    Pop,
    MakeList(usize),
    Index,
    Fetch(String),
    Extract(String),
    Call(String, usize),
    Builtin(String, usize),
    Effect(String, usize),
    PushFn(String),
    CallV(usize),
    MakeEnum(String, usize),
    MakeRec(Vec<String>),
    MakeMap(usize),
    Field(String),
    SetIndex(String),
    SetField(String, String),
    Tag,
    Payload(usize),
}

struct Chunk {
    instrs: Vec<Op>,
    params: Vec<String>,
}

fn s(j: &J) -> String { j.as_str().expect("string operand").to_string() }
fn u(j: &J) -> usize { j.as_u64().expect("usize operand") as usize }

fn load_op(arr: &[J]) -> Op {
    let op = arr[0].as_str().expect("op name");
    match op {
        "PUSH" => Op::Push(json_to_v(&arr[1])),
        "LOAD" => Op::Load(s(&arr[1])),
        "STORE" => Op::Store(s(&arr[1])),
        "BINOP" => Op::Binop(s(&arr[1])),
        "NOT" => Op::Not,
        "JUMP" => Op::Jump(u(&arr[1])),
        "JFALSE" => Op::JFalse(u(&arr[1])),
        "RET" => Op::Ret,
        "POP" => Op::Pop,
        "MAKELIST" => Op::MakeList(u(&arr[1])),
        "INDEX" => Op::Index,
        "FETCH" => Op::Fetch(s(&arr[1])),
        "EXTRACT" => Op::Extract(s(&arr[1])),
        "CALL" => Op::Call(s(&arr[1]), u(&arr[2])),
        "BUILTIN" => Op::Builtin(s(&arr[1]), u(&arr[2])),
        "EFFECT" => Op::Effect(s(&arr[1]), u(&arr[2])),
        "PUSHFN" => Op::PushFn(s(&arr[1])),
        "CALLV" => Op::CallV(u(&arr[1])),
        "MAKEENUM" => Op::MakeEnum(s(&arr[1]), u(&arr[2])),
        "MAKEREC" => Op::MakeRec(arr[1].as_array().unwrap().iter().map(s).collect()),
        "MAKEMAP" => Op::MakeMap(u(&arr[1])),
        "FIELD" => Op::Field(s(&arr[1])),
        "SETINDEX" => Op::SetIndex(s(&arr[1])),
        "SETFIELD" => Op::SetField(s(&arr[1]), s(&arr[2])),
        "TAG" => Op::Tag,
        "PAYLOAD" => Op::Payload(u(&arr[1])),
        other => panic!("unknown opcode {other}"),
    }
}

// ---------- builtins ----------
fn as_str(v: &V) -> &str { match v { V::Str(s) => s, _ => panic!("expected string") } }
fn as_int(v: &V) -> i64 { match v { V::Int(n) => *n, _ => panic!("expected int") } }

fn builtin(name: &str, args: &[V]) -> V {
    match name {
        "len" => match &args[0] {
            V::Str(sv) => V::Int(sv.chars().count() as i64),
            V::List(xs) => V::Int(xs.len() as i64),
            V::Map(m) => V::Int(m.len() as i64),
            V::Rec(r) => V::Int(r.len() as i64),
            _ => panic!("len: bad arg"),
        },
        "append" => match &args[0] {
            V::List(xs) => { let mut new = xs.clone(); new.push_back(args[1].clone()); V::List(new) }
            _ => panic!("append: not a list"),
        },
        "concat" => match (&args[0], &args[1]) {
            (V::List(a), V::List(b)) => { let mut r = a.clone(); r.append(b.clone()); V::List(r) }
            _ => panic!("concat: two lists"),
        },
        "abs" => V::Int(as_int(&args[0]).abs()),
        "min" => V::Int(as_int(&args[0]).min(as_int(&args[1]))),
        "max" => V::Int(as_int(&args[0]).max(as_int(&args[1]))),
        "mod" => { let (a, b) = (as_int(&args[0]), as_int(&args[1])); V::Int(((a % b) + b) % b) }
        // string primitives (semantics mirror eidos/builtins.py) ---------------
        "substring" => {
            let chars: Vec<char> = as_str(&args[0]).chars().collect();
            let n = chars.len() as i64;
            let lo = as_int(&args[1]).clamp(0, n) as usize;
            let hi = as_int(&args[2]).clamp(0, n) as usize;
            V::Str(if lo < hi { chars[lo..hi].iter().collect() } else { String::new() })
        }
        "contains" => V::Bool(as_str(&args[0]).contains(as_str(&args[1]))),
        "starts_with" => V::Bool(as_str(&args[0]).starts_with(as_str(&args[1]))),
        "ends_with" => V::Bool(as_str(&args[0]).ends_with(as_str(&args[1]))),
        "index_of" => V::Int(char_index_of(as_str(&args[0]), as_str(&args[1]))),
        "to_upper" => V::Str(as_str(&args[0]).to_uppercase()),
        "to_lower" => V::Str(as_str(&args[0]).to_lowercase()),
        "trim" => V::Str(as_str(&args[0]).trim().to_string()),
        "replace" => V::Str(as_str(&args[0]).replace(as_str(&args[1]), as_str(&args[2]))),
        "split" => V::List(as_str(&args[0]).split(as_str(&args[1]))
            .map(|p| V::Str(p.to_string())).collect()),
        // map primitives -------------------------------------------------------
        "keys" => match &args[0] {
            V::Map(es) => V::List(es.iter().map(|(k, _)| k.clone()).collect()),
            _ => panic!("keys: not a map") },
        "values" => match &args[0] {
            V::Map(es) => V::List(es.iter().map(|(_, v)| v.clone()).collect()),
            _ => panic!("values: not a map") },
        "has_key" => match &args[0] {
            V::Map(es) => V::Bool(es.contains_key(&args[1])),   // O(1)
            _ => panic!("has_key: not a map") },
        "get_or" => match &args[0] {
            V::Map(es) => es.get(&args[1]).cloned().unwrap_or_else(|| args[2].clone()),  // O(1)
            _ => panic!("get_or: not a map") },
        other => panic!("unknown builtin {other}"),
    }
}

// Character-index of `needle` in `hay`, Python str.find semantics (-1 if absent).
fn char_index_of(hay: &str, needle: &str) -> i64 {
    let h: Vec<char> = hay.chars().collect();
    let n: Vec<char> = needle.chars().collect();
    if n.is_empty() { return 0; }
    if n.len() > h.len() { return -1; }
    for i in 0..=(h.len() - n.len()) {
        if h[i..i + n.len()] == n[..] { return i as i64; }
    }
    -1
}

fn binop(op: &str, a: V, b: V) -> V {
    match op {
        "+" => match (&a, &b) {
            (V::Int(x), V::Int(y)) => V::Int(x + y),
            _ => V::Str(format!("{}{}", a.pystr(), b.pystr())),
        },
        "-" => if let (V::Int(x), V::Int(y)) = (&a, &b) { V::Int(x - y) } else { panic!("-") },
        "*" => if let (V::Int(x), V::Int(y)) = (&a, &b) { V::Int(x * y) } else { panic!("*") },
        "==" => V::Bool(a == b),
        "!=" => V::Bool(a != b),
        "<" => V::Bool(cmp_lt(&a, &b)),
        ">" => V::Bool(cmp_lt(&b, &a)),
        "<=" => V::Bool(!cmp_lt(&b, &a)),
        ">=" => V::Bool(!cmp_lt(&a, &b)),
        "and" => if a.truthy() { b } else { a },
        "or" => if a.truthy() { a } else { b },
        other => panic!("unknown binop {other}"),
    }
}

fn cmp_lt(a: &V, b: &V) -> bool {
    match (a, b) {
        (V::Int(x), V::Int(y)) => x < y,
        (V::Str(x), V::Str(y)) => x < y,   // lexicographic, like Python str ordering
        (V::Bool(x), V::Bool(y)) => !x & y,
        _ => panic!("ordering across incomparable types"),
    }
}

// ---------- VM ----------
struct Vm {
    chunks: HashMap<String, Arc<Chunk>>,
    sources: HashMap<String, V>,
    inputs: HashMap<String, V>,
    // Closed-type domains for runtime `extract` validation: type name -> allowed
    // values. If a type has a domain, `extract<T>` checks its output is inside it
    // (runtime defense-in-depth, not just the compile-time trust proof).
    domains: HashMap<String, Vec<V>>,
    trace: Vec<(String, Vec<V>)>,
}

impl Vm {
    // Resolve an effect / input-capability call. If the capability's provided
    // value is a Map, the call is arg-sensitive (lookup by the first arg) — this
    // lets `loadSource(moduleName)` return different module sources, which the
    // self-hosted compiler's import resolver relies on. Both Op::Effect and the
    // CallV effect-fallback route through here so they behave identically.
    fn effect(&self, name: &str, args: &[V]) -> V {
        match self.inputs.get(name) {
            Some(V::Map(es)) if !args.is_empty() =>
                es.get(&args[0]).cloned().unwrap_or(V::Unit),   // O(1)
            Some(v) => v.clone(),
            None => V::Unit,
        }
    }

    fn exec(&mut self, chunk_name: &str, mut locals: HashMap<String, V>) -> V {
        // Guard Rust-recursion depth (dropped when this frame returns, covering
        // every early-return path). Tail calls reuse this frame via the loop
        // below, so they do not count against the limit.
        let _depth = DepthGuard::enter();
        // Trampoline for tail-call optimization: a `CALL` immediately followed by
        // `RET` reuses this frame (loop) instead of recursing. The self-hosted
        // compiler is written in a tail-recursive functional style, so without
        // TCO a large input overflows the Rust stack.
        let mut chunk = self.chunks.get(chunk_name)
            .unwrap_or_else(|| panic!("no chunk {chunk_name}")).clone();
        'tail: loop {
        let cur = chunk.clone();
        let instrs = &cur.instrs;
        let mut stack: Vec<V> = Vec::new();
        let mut ip = 0usize;
        while ip < instrs.len() {
            if STEPS.fetch_add(1, Ordering::Relaxed) >= MAX_STEPS.load(Ordering::Relaxed) {
                panic!("step limit exceeded ({} steps) — possible infinite loop", MAX_STEPS.load(Ordering::Relaxed));
            }
            let op = &instrs[ip];
            ip += 1;
            match op {
                Op::Push(v) => stack.push(v.clone()),
                Op::Load(n) => stack.push(match locals.get(n) {
                    Some(v) => v.clone(),
                    // Not a local: a bare function / builtin / effect name used in
                    // value position (the callee of an indirect `LOAD n; CALLV`).
                    // Defer resolution to CALLV, which dispatches FnRef -> chunk,
                    // builtin, or effect. This is how the self-hosted codegen emits
                    // calls to effects like loadSource/emit (it doesn't special-case
                    // them into EFFECT the way the Python codegen does).
                    None => V::FnRef(n.clone()),
                }),
                Op::Store(n) => { let v = stack.pop().unwrap(); locals.insert(n.clone(), v); }
                Op::Binop(o) => { let b = stack.pop().unwrap(); let a = stack.pop().unwrap();
                    stack.push(binop(o, a, b)); }
                Op::Not => { let v = stack.pop().unwrap(); stack.push(V::Bool(!v.truthy())); }
                Op::Jump(t) => ip = *t,
                Op::JFalse(t) => { if !stack.pop().unwrap().truthy() { ip = *t; } }
                Op::Ret => return stack.pop().unwrap(),
                Op::Pop => { stack.pop(); }
                Op::MakeList(k) => { let at = stack.len() - k;
                    let items = stack.split_off(at);
                    stack.push(V::List(items.into_iter().collect())); }
                Op::Index => { let idx = stack.pop().unwrap(); let c = stack.pop().unwrap();
                    stack.push(index(&c, &idx)); }
                Op::Fetch(src) => stack.push(self.sources.get(src)
                    .cloned().unwrap_or(V::Unit)),
                Op::Extract(ty) => {
                    // Runtime domain-clamp: if a domain is declared for this closed
                    // type, the extracted value MUST be one of its allowed values,
                    // else extraction fails (untrusted data that doesn't conform to
                    // the closed type cannot cross the trust boundary). No domain =>
                    // identity (the compile-time trust proof already covered it).
                    if let Some(dom) = self.domains.get(ty) {
                        let v = stack.last().expect("extract: empty stack");
                        if !dom.contains(v) {
                            panic!("extract<{ty}>: value {} is outside the closed-type domain \
                                    (untrusted input did not conform)", v.pyrepr());
                        }
                    }
                }
                Op::Call(name, argc) => {
                    let at = stack.len() - argc;
                    let args = stack.split_off(at);
                    let callee = self.chunks.get(name).unwrap().clone();
                    let locs: HashMap<String, V> = callee.params.iter().cloned()
                        .zip(args.into_iter()).collect();
                    if matches!(instrs.get(ip), Some(Op::Ret)) {
                        chunk = callee;         // tail call: reuse this frame
                        locals = locs;
                        continue 'tail;
                    }
                    let r = self.exec(name, locs);
                    stack.push(r);
                }
                Op::Builtin(name, argc) => {
                    let at = stack.len() - argc;
                    let args = stack.split_off(at);
                    stack.push(builtin(name, &args));
                }
                Op::Effect(name, argc) => {
                    let at = stack.len() - argc;
                    let args = stack.split_off(at);
                    let r = self.effect(name, &args);
                    self.trace.push((name.clone(), args));
                    stack.push(r);
                }
                Op::PushFn(n) => stack.push(V::FnRef(n.clone())),
                Op::CallV(argc) => {
                    let fnv = stack.pop().unwrap();
                    let at = stack.len() - argc;
                    let args = stack.split_off(at);
                    let name = match &fnv { V::FnRef(n) => n.clone(), V::Str(s) => s.clone(),
                        _ => panic!("not callable") };
                    if let Some(callee) = self.chunks.get(&name).cloned() {
                        let locs: HashMap<String, V> = callee.params.iter().cloned()
                            .zip(args.into_iter()).collect();
                        if matches!(instrs.get(ip), Some(Op::Ret)) {
                            chunk = callee;     // tail call: reuse this frame
                            locals = locs;
                                continue 'tail;
                        }
                        let r = self.exec(&name, locs);
                        stack.push(r);
                    } else if is_builtin(&name) {
                        stack.push(builtin(&name, &args));
                    } else {
                        // An indirect call to a name that is neither a chunk nor a
                        // builtin is an effect/input capability — use the SAME
                        // arg-sensitive input lookup as Op::Effect (the self-hosted
                        // codegen emits effect calls as LOAD name; CALLV, so this
                        // path must resolve loadSource("mod") like EFFECT does).
                        let r = self.effect(&name, &args);
                        self.trace.push((name.clone(), args));
                        stack.push(r);
                    }
                }
                Op::MakeEnum(tag, argc) => { let at = stack.len() - argc;
                    let args = stack.split_off(at); stack.push(V::Enum(tag.clone(), args)); }
                Op::MakeRec(names) => { let at = stack.len() - names.len();
                    let vals = stack.split_off(at);
                    stack.push(V::Rec(names.iter().cloned().zip(vals.into_iter()).collect())); }
                Op::MakeMap(k) => { let at = stack.len() - 2 * k;
                    let flat = stack.split_off(at);
                    let mut es: IndexMap<V, V> = IndexMap::new();
                    let mut it = flat.into_iter();
                    while let (Some(key), Some(val)) = (it.next(), it.next()) { es.insert(key, val); }
                    stack.push(V::Map(es)); }
                Op::Field(name) => { let v = stack.pop().unwrap(); stack.push(field(&v, name)); }
                Op::SetIndex(name) => {
                    let value = stack.pop().unwrap();
                    let index = stack.pop().unwrap();
                    let container = stack.pop().unwrap();
                    let new = set_index(container, index, value);
                    locals.insert(name.clone(), new);
                }
                Op::SetField(name, fname) => {
                    let value = stack.pop().unwrap();
                    let rec = stack.pop().unwrap();
                    let new = set_field(rec, fname, value);
                    locals.insert(name.clone(), new);
                }
                Op::Tag => { let v = stack.pop().unwrap();
                    stack.push(match v { V::Enum(t, _) => V::Str(t), other => other }); }
                Op::Payload(i) => { let v = stack.pop().unwrap();
                    match v { V::Enum(_, p) => stack.push(p[*i].clone()),
                        _ => panic!("payload of non-enum") }; }
            }
        }
        return V::Unit;   // fell off the end (void body) — leave the trampoline
        }
    }
}

fn is_builtin(name: &str) -> bool {
    matches!(name, "len" | "append" | "abs" | "min" | "max" | "mod"
        | "substring" | "contains" | "starts_with" | "ends_with" | "index_of"
        | "to_upper" | "to_lower" | "trim" | "replace" | "split"
        | "keys" | "values" | "has_key" | "get_or" | "concat")
}

fn index(c: &V, idx: &V) -> V {
    match (c, idx) {
        (V::List(xs), V::Int(i)) => xs[*i as usize].clone(),
        (V::Str(s), V::Int(i)) => V::Str(s.chars().nth(*i as usize).unwrap().to_string()),
        (V::Map(es), key) => es.get(key).cloned()
            .unwrap_or_else(|| panic!("key not found")),   // O(1)
        _ => panic!("bad index"),
    }
}

fn field(v: &V, name: &str) -> V {
    match v {
        V::Rec(fs) => fs.iter().find(|(k, _)| k == name)
            .map(|(_, x)| x.clone()).unwrap_or_else(|| panic!("no field {name}")),
        _ => panic!("field of non-record"),
    }
}

fn set_index(container: V, idx: V, value: V) -> V {
    match container {
        V::List(mut xs) => { if let V::Int(i) = idx { xs.set(i as usize, value); } V::List(xs) }
        V::Map(mut es) => { es.insert(idx, value); V::Map(es) }   // O(1), preserves order
        _ => panic!("setindex on non-container"),
    }
}

fn set_field(rec: V, fname: &str, value: V) -> V {
    match rec {
        V::Rec(mut fs) => {
            if let Some(slot) = fs.iter_mut().find(|(k, _)| k == fname) { slot.1 = value; }
            else { fs.push((fname.to_string(), value)); }
            V::Rec(fs)
        }
        _ => panic!("setfield on non-record"),
    }
}

fn load_chunks(j: &J) -> HashMap<String, Arc<Chunk>> {
    let mut out = HashMap::new();
    for (name, chunk) in j.as_object().expect("chunks object") {
        let instrs = chunk["instrs"].as_array().unwrap().iter()
            .map(|i| load_op(i.as_array().unwrap())).collect();
        let params = chunk["params"].as_array().unwrap().iter().map(s).collect();
        out.insert(name.clone(), Arc::new(Chunk { instrs, params }));
    }
    out
}

// Read every `*.do` file in `dir` into (module-name-without-ext -> source).
fn read_srcdir(dir: &str, map: &mut IndexMap<V, V>) {
    let entries = std::fs::read_dir(dir).unwrap_or_else(|e| panic!("read --srcdir {dir}: {e}"));
    for e in entries.flatten() {
        let p = e.path();
        if p.extension().and_then(|x| x.to_str()) == Some("do") {
            let name = p.file_stem().and_then(|x| x.to_str()).unwrap_or("").to_string();
            let src = std::fs::read_to_string(&p).unwrap_or_default();
            map.insert(V::Str(name), V::Str(src));
        }
    }
}

// ============================ CLI front-end ================================
// The published `eidos` binary is self-contained: the self-hosted checker and
// compiler are embedded as bytecode, and the module/stdlib sources they load at
// runtime are embedded too — so `eidos check|compile|run <file>` needs no adjacent
// files and no Python. The embedded bytecode is REPRODUCIBLE: it is exactly what
// this binary emits when it compiles the embedded toolchain source (verified by
// `eidos bootstrap --verify`), so the trusted core has no opaque provenance.

const VERSION: &str = env!("CARGO_PKG_VERSION");
const CHECKER_BC: &str = include_str!("../bootstrap/checker3.bc.json");
const COMPILER_BC: &str = include_str!("../bootstrap/compiler.bc.json");
// Source of the trusted core, embedded so `bootstrap --verify` can recompile it.
const COMPILER_SRC: &str = include_str!("../../examples/compiler.do");
const CHECKER_SRC: &str = include_str!("../../examples/checker3.do");
// Modules that a program (or the toolchain) may `import` at runtime via loadSource.
const EMBEDDED_MODULES: &[(&str, &str)] = &[
    ("eidos_ast", include_str!("../../examples/eidos_ast.do")),
    ("codegen",   include_str!("../../examples/codegen.do")),
    ("lists",     include_str!("../../eidos/stdlib/lists.do")),
    ("strings",   include_str!("../../eidos/stdlib/strings.do")),
];

// Build the loadSource map: embedded modules + sibling `.do` files of the input +
// the input program itself (as "input.do").
fn load_map(input_src: &str, input_dir: Option<&str>) -> IndexMap<V, V> {
    let mut m: IndexMap<V, V> = IndexMap::new();
    for (name, src) in EMBEDDED_MODULES { m.insert(V::Str((*name).into()), V::Str((*src).into())); }
    if let Some(d) = input_dir { read_srcdir(d, &mut m); }
    m.insert(V::Str("input.do".into()), V::Str(input_src.into()));
    m
}

fn parse_domains(j: &J) -> HashMap<String, Vec<V>> {
    j.get("domains").and_then(|s| s.as_object()).map(|o|
        o.iter().map(|(k, v)| (k.clone(), match v {
            J::Array(xs) => xs.iter().map(json_to_v).collect(), _ => vec![],
        })).collect()).unwrap_or_default()
}

// Run a bytecode document (with an optional loadSource map) and return its trace.
// Wall-clock timeout (seconds) for a single VM run. Overridable via --timeout.
static TIMEOUT_SECS: AtomicU64 = AtomicU64::new(120);

// Extract a human-readable message from a caught panic payload.
fn panic_msg(e: Box<dyn std::any::Any + Send>) -> String {
    if let Some(s) = e.downcast_ref::<&str>() { s.to_string() }
    else if let Some(s) = e.downcast_ref::<String>() { s.clone() }
    else { "unknown runtime fault".to_string() }
}

// Run a bytecode document (with an optional loadSource map) and return its trace,
// or a structured error. Every failure path — malformed bytecode, a VM panic from
// any internal fault site, the step limit, or the wall-clock timeout — is caught
// and returned as Err instead of crashing the process.
// ---- fuzzing entry points (used by native-vm/fuzz) ----
// These hide the internal value type behind Result<(), String> and let a fuzz
// harness set tight limits so each iteration is fast and self-terminating.
pub fn set_limits(max_steps: u64, timeout_secs: u64) {
    MAX_STEPS.store(max_steps, Ordering::Relaxed);
    TIMEOUT_SECS.store(timeout_secs.max(1), Ordering::Relaxed);
}
/// Run arbitrary (possibly malformed) bytecode. Must never panic the process.
pub fn fuzz_run_bytecode(text: &str) -> Result<(), String> { run_doc(text, None).map(|_| ()) }
/// Compile+check arbitrary (possibly malformed) source. Must never panic the process.
pub fn fuzz_check_source(src: &str) -> Result<(), String> {
    run_doc(CHECKER_BC, Some(load_map(src, None))).map(|_| ())
}

fn run_doc(bc_text: &str, load: Option<IndexMap<V, V>>) -> Result<Vec<(String, Vec<V>)>, String> {
    STEPS.store(0, Ordering::Relaxed);
    DEPTH.store(0, Ordering::Relaxed);
    // Only the surface JSON parse happens here (it returns Result, never panics).
    // ALL structural interpretation — load_chunks / json_to_v / domains — happens
    // inside the caught closure, so a malformed-but-valid-JSON document (e.g.
    // "chunks" not an array) is reported as a clean Err, not a process abort.
    let j: J = serde_json::from_str(bc_text).map_err(|e| format!("malformed bytecode json: {e}"))?;
    // Large stack: the tree-walking VM nests deeply (compiler compiling its source).
    // catch_unwind converts any internal panic into a clean Err; recv_timeout bounds
    // wall time even if the VM thread is still spinning.
    let (tx, rx) = std::sync::mpsc::channel();
    let _ = std::thread::Builder::new().stack_size(1024 * 1024 * 1024)
        .spawn(move || {
            let res = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
                let chunks = load_chunks(&j["chunks"]);
                let sources = j.get("sources").and_then(|s| s.as_object()).map(|o|
                    o.iter().map(|(k, v)| (k.clone(), json_to_v(v))).collect()).unwrap_or_default();
                let mut inputs: HashMap<String, V> = j.get("inputs").and_then(|s| s.as_object()).map(|o|
                    o.iter().map(|(k, v)| (k.clone(), json_to_v(v))).collect()).unwrap_or_default();
                let domains = parse_domains(&j);
                if let Some(m) = load { inputs.insert("loadSource".into(), V::Map(m)); }
                let mut vm = Vm { chunks, sources, inputs, domains, trace: Vec::new() };
                vm.exec("", HashMap::new()); vm.trace
            }));
            let _ = tx.send(res.map_err(panic_msg));
        });
    let secs = TIMEOUT_SECS.load(Ordering::Relaxed);
    match rx.recv_timeout(std::time::Duration::from_secs(secs)) {
        Ok(Ok(trace)) => Ok(trace),
        Ok(Err(msg)) => Err(format!("runtime fault: {msg}")),
        Err(std::sync::mpsc::RecvTimeoutError::Timeout) =>
            Err(format!("execution timed out after {secs}s (raise with --timeout)")),
        Err(std::sync::mpsc::RecvTimeoutError::Disconnected) =>
            Err("vm thread aborted".to_string()),
    }
}

fn first_emit(trace: &[(String, Vec<V>)]) -> Option<&V> {
    trace.iter().find(|(n, _)| n == "emit").and_then(|(_, a)| a.first())
}

fn trace_json(trace: &[(String, Vec<V>)]) -> String {
    let arr: Vec<J> = trace.iter().map(|(name, args)|
        J::Array(vec![J::from(name.clone()), J::Array(args.iter().map(|a| a.to_json()).collect())])).collect();
    let mut out = serde_json::Map::new();
    out.insert("trace".into(), J::Array(arr));
    J::Object(out).to_string()
}

// Read a source file, or exit 2 (usage) with a clean message on error.
fn read_or_die(path: &str) -> String {
    match std::fs::read_to_string(path) {
        Ok(s) => s,
        Err(e) => { eprintln!("eidos: cannot read {path}: {e}"); std::process::exit(2); }
    }
}
fn dir_of(path: &str) -> Option<String> {
    std::path::Path::new(path).parent().and_then(|p| {
        let s = p.to_string_lossy().to_string();
        if s.is_empty() { None } else { Some(s) }
    })
}

// Pull --max-steps N / --timeout SECS out of the args (setting the limit atomics)
// and return the first remaining positional argument. Bad numeric values exit 2.
fn parse_flags(rest: &[String]) -> Result<Option<String>, i32> {
    let mut positional: Option<String> = None;
    let mut i = 0;
    while i < rest.len() {
        match rest[i].as_str() {
            "--max-steps" => {
                match rest.get(i + 1).and_then(|s| s.parse::<u64>().ok()) {
                    Some(n) => { MAX_STEPS.store(n, Ordering::Relaxed); i += 2; }
                    None => { eprintln!("eidos: --max-steps needs a positive integer"); return Err(2); }
                }
            }
            "--timeout" => {
                match rest.get(i + 1).and_then(|s| s.parse::<u64>().ok()).filter(|n| *n > 0) {
                    Some(n) => { TIMEOUT_SECS.store(n, Ordering::Relaxed); i += 2; }
                    None => { eprintln!("eidos: --timeout needs a positive integer (seconds)"); return Err(2); }
                }
            }
            other => { if positional.is_none() { positional = Some(other.to_string()); } i += 1; }
        }
    }
    Ok(positional)
}

fn cmd_check(file: Option<String>) -> i32 {
    let file = match file { Some(f) => f, None => { eprintln!("usage: eidos check <file.do>"); return 2; } };
    let src = read_or_die(&file);
    match run_doc(CHECKER_BC, Some(load_map(&src, dir_of(&file).as_deref()))) {
        Ok(trace) => match first_emit(&trace) {
            Some(V::Str(s)) if s == "SAFE"   => { println!("SAFE"); 0 }
            Some(V::Str(s)) if s == "UNSAFE" => { println!("UNSAFE"); 1 }
            _ => { eprintln!("eidos: checker produced no verdict"); 3 }
        },
        Err(e) => { eprintln!("eidos: {e}"); 3 }
    }
}

fn compile_to_bytecode(file: &str) -> Result<String, i32> {
    let src = read_or_die(file);
    match run_doc(COMPILER_BC, Some(load_map(&src, dir_of(file).as_deref()))) {
        Ok(trace) => match first_emit(&trace) {
            Some(V::Str(s)) => Ok(s.clone()),
            _ => { eprintln!("eidos: compiler produced no output"); Err(3) }
        },
        Err(e) => { eprintln!("eidos: {e}"); Err(3) }
    }
}
fn cmd_compile(file: Option<String>) -> i32 {
    let file = match file { Some(f) => f, None => { eprintln!("usage: eidos compile <file.do>"); return 2; } };
    match compile_to_bytecode(&file) { Ok(bc) => { print!("{bc}"); 0 } Err(c) => c }
}

// Compile embedded source with the embedded compiler and return the emitted bytecode.
fn compile_embedded(src: &str) -> Result<String, String> {
    match run_doc(COMPILER_BC, Some(load_map(src, None)))?.iter()
        .find(|(n, _)| n == "emit").and_then(|(_, a)| a.first()) {
        Some(V::Str(s)) => Ok(s.clone()),
        _ => Err("compiler emitted nothing".into()),
    }
}

// `eidos bootstrap --verify`: re-derive the trusted core from its embedded source
// using the embedded compiler, and confirm it reproduces the embedded bytecode
// byte-for-byte. This proves the checker/compiler this binary runs are exactly
// what its own source compiles to — no opaque, unverifiable blob.
fn cmd_bootstrap(rest: &[String]) -> i32 {
    if rest.first().map(|s| s.as_str()) != Some("--verify") {
        eprintln!("usage: eidos bootstrap --verify"); return 2;
    }
    let mut ok = true;
    for (name, src, embedded) in [
        ("compiler.bc.json", COMPILER_SRC, COMPILER_BC),
        ("checker3.bc.json", CHECKER_SRC, CHECKER_BC),
    ] {
        match compile_embedded(src) {
            Ok(bc) if bc == embedded => println!("  ok   {name}  (recompiled, byte-identical)"),
            Ok(bc) => { ok = false;
                println!("  FAIL {name}  (recompiled {} bytes vs embedded {} bytes)", bc.len(), embedded.len()); }
            Err(e) => { ok = false; println!("  FAIL {name}  ({e})"); }
        }
    }
    if ok { println!("bootstrap verified: the embedded toolchain reproduces from its own source."); 0 }
    else { eprintln!("eidos: bootstrap verification FAILED"); 1 }
}
fn cmd_run(file: Option<String>) -> i32 {
    let file = match file { Some(f) => f, None => { eprintln!("usage: eidos run <file.do>"); return 2; } };
    let bc = match compile_to_bytecode(&file) { Ok(bc) => bc, Err(c) => return c };
    match run_doc(&bc, None) {
        Ok(trace) => { println!("{}", trace_json(&trace)); 0 }
        Err(e) => { eprintln!("eidos: {e}"); 3 }
    }
}
// run-bytecode is the fully-general runner: it can execute an arbitrary compiled
// document, optionally wiring a loadSource capability (embedded modules + sibling
// .do files + an --input program) so a *compiler* bytecode can be driven directly.
// --emit prints only the first emitted value (e.g. the bytecode a compiler emits),
// enabling gen2->gen3 fixpoint checks without any external glue.
fn cmd_run_bytecode(rest: &[String]) -> i32 {
    let mut bc_path: Option<String> = None;
    let mut input_file: Option<String> = None;
    let mut srcdirs: Vec<String> = Vec::new();
    let mut emit_only = false;
    let mut i = 0;
    while i < rest.len() {
        match rest[i].as_str() {
            "--max-steps" => match rest.get(i + 1).and_then(|s| s.parse::<u64>().ok()) {
                Some(n) => { MAX_STEPS.store(n, Ordering::Relaxed); i += 2; }
                None => { eprintln!("eidos: --max-steps needs a positive integer"); return 2; } },
            "--timeout" => match rest.get(i + 1).and_then(|s| s.parse::<u64>().ok()).filter(|n| *n > 0) {
                Some(n) => { TIMEOUT_SECS.store(n, Ordering::Relaxed); i += 2; }
                None => { eprintln!("eidos: --timeout needs a positive integer"); return 2; } },
            "--input" => match rest.get(i + 1) {
                Some(f) => { input_file = Some(f.clone()); i += 2; }
                None => { eprintln!("eidos: --input needs a file"); return 2; } },
            "--srcdir" => match rest.get(i + 1) {
                Some(d) => { srcdirs.push(d.clone()); i += 2; }
                None => { eprintln!("eidos: --srcdir needs a directory"); return 2; } },
            "--emit" => { emit_only = true; i += 1; }
            other => { if bc_path.is_none() { bc_path = Some(other.to_string()); } i += 1; }
        }
    }
    let text = match &bc_path {
        Some(f) => read_or_die(f),
        None => { let mut b = String::new();
            if std::io::stdin().read_to_string(&mut b).is_err() { eprintln!("eidos: read stdin failed"); return 2; } b }
    };
    // If any loadSource wiring was requested, build the module map.
    let load = if input_file.is_some() || !srcdirs.is_empty() {
        let mut m: IndexMap<V, V> = IndexMap::new();
        for (name, src) in EMBEDDED_MODULES { m.insert(V::Str((*name).into()), V::Str((*src).into())); }
        for d in &srcdirs { read_srcdir(d, &mut m); }
        if let Some(f) = &input_file { m.insert(V::Str("input.do".into()), V::Str(read_or_die(f))); }
        Some(m)
    } else { None };
    match run_doc(&text, load) {
        Ok(trace) => {
            if emit_only {
                match first_emit(&trace) { Some(V::Str(s)) => print!("{s}"), _ => {} }
            } else { println!("{}", trace_json(&trace)); }
            0
        }
        Err(e) => { eprintln!("eidos: {e}"); 3 }
    }
}

fn usage() {
    eprintln!("eidos {VERSION} — injection-safe language toolchain (self-hosted, zero-Python)\n\
\n\
USAGE:\n\
    eidos check   <file.do>          verify injection safety -> SAFE (exit 0) / UNSAFE (exit 1)\n\
    eidos compile <file.do>          compile to bytecode JSON (stdout)\n\
    eidos run     <file.do>          compile then run; prints the effect trace\n\
    eidos run-bytecode <bc.json>     run a compiled bytecode file (or stdin)\n\
    eidos bootstrap --verify         re-derive the embedded toolchain from its source\n\
    eidos --version | --help\n\
\n\
OPTIONS (check/compile/run/run-bytecode):\n\
    --max-steps N    cap total VM instructions (default 20000000000)\n\
    --timeout SECS   wall-clock limit per run (default 120)\n\
\n\
EXIT CODES: 0 ok/SAFE  1 UNSAFE  2 usage error  3 runtime error");
}

pub fn run() -> i32 {
    // Suppress the default panic hook: internal VM faults are caught in run_doc and
    // reported as clean errors, so no Rust backtrace should reach the user.
    std::panic::set_hook(Box::new(|_| {}));
    let args: Vec<String> = std::env::args().skip(1).collect();
    let sub = args.first().map(|s| s.as_str());
    let code = match sub {
        Some("--version") | Some("-V") | Some("version") => { println!("eidos {VERSION}"); 0 }
        Some("--help") | Some("-h") | Some("help") => { usage(); 0 }
        None => { usage(); 2 }
        Some("run-bytecode") => cmd_run_bytecode(&args[1..]),
        Some("bootstrap") => cmd_bootstrap(&args[1..]),
        Some(cmd @ ("check" | "compile" | "run")) => {
            match parse_flags(&args[1..]) {
                Err(c) => c,
                Ok(file) => match cmd {
                    "check"        => cmd_check(file),
                    "compile"      => cmd_compile(file),
                    _              => cmd_run(file),
                },
            }
        }
        Some(other) => { eprintln!("eidos: unknown subcommand '{other}'"); usage(); 2 }
    };
    code
}
