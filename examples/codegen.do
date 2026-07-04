# codegen.do — the BACK-END of the self-hosted Eidos compiler, in Eidos.
# Walks the AST from eidos_ast's parser and emits bytecode as the exact JSON the
# native VM (eidos-vm) reads. Coverage: functions (each -> its own chunk, with
# CALL/RET), control flow (if/while lowered to jumps with absolute targets),
# assignment, binary operators (BINOP), plus the injection-safety core. Together
# with the parser this is a compiler for a real slice of Eidos, written entirely
# in Eidos — the rung that lets the toolchain compile without Python.
import eidos_ast

# A bytecode instruction, as a typed variant so the serializer knows each
# operand's type without runtime introspection.
type Ins =
    IPushI(v)          # PUSH an int literal
  | IPushB(b)          # PUSH a bool literal (b is "true" / "false")
  | IPushNull          # PUSH null  (function epilogue)
  | IStore(nm)
  | ILoad(nm)
  | IFetch(src)
  | IExtract(ty)
  | IEffect(nm, argc)  # EFFECT (sink / input capability)
  | IBuiltin(nm, argc)
  | ICall(nm, argc)    # call a user-function chunk
  | ICallV(argc)       # indirect call through a loaded value
  | IPushFn(nm)        # first-class function reference (fn name used as a value)
  | IRet
  | IJump(t)           # absolute jump target
  | IJFalse(t)
  | IBinop(op)
  | IMakeRec(fnames)   # build a record from the top `len(fnames)` stack values
  | IField(fname)
  | IMakeList(n)       # build a list from the top n stack values
  | IMakeMap(n)        # build a map from the top 2n stack values (k,v interleaved)
  | IIndex             # container[index]
  | IPushS(s)          # PUSH a string (nullary variant tag)
  | IMakeEnum(nm, argc)
  | ITag               # tag of an enum value
  | IPayload(idx)      # payload[idx] of an enum value
  | IPop

# A compiled chunk: a function body (or "" for top level).
type Chunk = Chunk(cname, instrs, params)

fn is_sink(name) {
  return name == "send" or name == "delete" or name == "log"
      or name == "post" or name == "emit"
}

fn is_builtin(name) {
  return name == "len" or name == "append" or name == "abs" or name == "min"
      or name == "max" or name == "mod" or name == "substring"
      or name == "contains" or name == "index_of"
      or name == "starts_with" or name == "ends_with" or name == "to_upper"
      or name == "to_lower" or name == "trim" or name == "replace"
      or name == "split" or name == "keys" or name == "values"
      or name == "has_key" or name == "get_or" or name == "concat"
}

# A Capitalized name is an enum variant (Num, Add, Prog, IPop, ...); lowercase is
# a function/sink/builtin. This is the same kind of naming heuristic as is_sink,
# and matches Eidos convention (and the compiler's own source).
fn is_variant(name) {
  let c = substring(name, 0, 1)
  return c >= "A" and c <= "Z"
}

# --- string <-> int helpers ---------------------------------------------
fn digit_val(c) { return index_of("0123456789", c) }
fn parse_int(s) { return parse_int_loop(s, 0, 0) }
fn parse_int_loop(s, i, acc) {
  if i >= len(s) { return acc }
  else { return parse_int_loop(s, i + 1, acc * 10 + digit_val(substring(s, i, i + 1))) }
}
fn int_str(n) { return "" + n }

# list `concat(xs, ys)` comes from the `lists` stdlib (imported via eidos_ast).

# Unreachable arms return this (never []): a bare [] is inferred list<unit> and
# joining it with real list<Ins> arms would degrade the element type to unit,
# breaking a later `match` on an element. A non-empty Ins list keeps every arm
# list<Ins>. (These arms never run for a well-formed AST.)
fn dead_code() { return [IPop] }

# --- codegen: expressions (linear, no jumps) ----------------------------
# `fns` = the set of top-level function names, so a bare name that is a function
# (used as a value / passed to a higher-order fn) emits PUSHFN, and a call to one
# emits a direct CALL (vs an indirect CALLV through a local holding a fn value).
fn gen_expr(nd, fns) {
  match nd {
    Fetch(src) => { return [IFetch(src)] }
    Extract(ty, e, conf) => { return append(gen_expr(e, fns), IExtract(ty)) }
    VarRef(nm) => {
      if is_variant(nm) { return [IPushS(nm)] }        # nullary variant: its tag string
      else {
        if includes(fns, nm) { return [IPushFn(nm)] }  # function used as a value
        else { return [ILoad(nm)] }
      }
    }
    IntLit(v) => { return [IPushI(parse_int(v))] }
    StrLit(sv) => { return [IPushS(sv)] }
    BoolLit(bv) => { return [IPushB(bv)] }
    Budget(n) => { return dead_code() }
    Allow(kinds) => { return dead_code() }
    Bin(op, l, r) => { return append(concat(gen_expr(l, fns), gen_expr(r, fns)), IBinop(op)) }
    Call(nm, ar) => { return gen_call(nm, ar, fns) }
    RecLit(fnames, fvals) => { return append(gen_args(fvals, 0, [], fns), IMakeRec(fnames)) }
    FieldAcc(rec, fname) => { return append(gen_expr(rec, fns), IField(fname)) }
    ListLit(elems) => { return append(gen_args(elems, 0, [], fns), IMakeList(len(elems))) }
    MapLit(kexprs, vexprs) => { return append(gen_kv(kexprs, vexprs, 0, [], fns), IMakeMap(len(kexprs))) }
    IndexAcc(cont, idx) => { return append(concat(gen_expr(cont, fns), gen_expr(idx, fns)), IIndex) }
    Prog(ss) => { return dead_code() }
    Let(nm, e) => { return dead_code() }
    Quar(bd) => { return dead_code() }
    Priv(bd) => { return dead_code() }
    Commit(bd) => { return dead_code() }
    Using(caps, bd) => { return dead_code() }
    FnDef(fname, ps, body) => { return dead_code() }
    Ret(e) => { return dead_code() }
    If(c, tb, eb) => { return dead_code() }
    While(c, wb) => { return dead_code() }
    Asgn(nm, e) => { return dead_code() }
    TypeDecl(tname, vnames, arities) => { return dead_code() }
    Match(scrut, arms) => { return dead_code() }
    Import(mname) => { return dead_code() }
    Grant(names, mods) => { return dead_code() }
  }
}

fn gen_call(nm, ar, fns) {
  let argcode = gen_args(ar, 0, [], fns)
  let argc = len(ar)
  if is_sink(nm) { return append(argcode, IEffect(nm, argc)) }
  else {
    if is_builtin(nm) { return append(argcode, IBuiltin(nm, argc)) }
    else {
      if is_variant(nm) { return append(argcode, IMakeEnum(nm, argc)) }
      else {
        if includes(fns, nm) { return append(argcode, ICall(nm, argc)) }
        else { return append(append(argcode, ILoad(nm)), ICallV(argc)) }  # indirect
      }
    }
  }
}

fn gen_args(ar, i, acc, fns) {
  if i >= len(ar) { return acc }
  else { return gen_args(ar, i + 1, concat(acc, gen_expr(ar[i], fns)), fns) }
}

fn gen_kv(ks, vs, i, acc, fns) {
  if i >= len(ks) { return acc }
  else {
    return gen_kv(ks, vs, i + 1, concat(concat(acc, gen_expr(ks[i], fns)), gen_expr(vs[i], fns)), fns)
  }
}

# --- codegen: statements (base = absolute index of the first instr) ------
fn gen_stmts(ss, i, base, acc, fns) {
  if i >= len(ss) { return acc }
  else {
    let code = gen_stmt(ss[i], base + len(acc), fns)
    return gen_stmts(ss, i + 1, base, concat(acc, code), fns)
  }
}

fn gen_stmt(nd, base, fns) {
  match nd {
    Let(nm, e) => { return append(gen_expr(e, fns), IStore(nm)) }
    Asgn(nm, e) => { return append(gen_expr(e, fns), IStore(nm)) }
    Ret(e) => { return append(gen_expr(e, fns), IRet) }
    Call(nm, ar) => { return append(gen_call(nm, ar, fns), IPop) }
    Bin(op, l, r) => { return append(gen_expr(nd, fns), IPop) }
    Quar(bd) => { return gen_stmts(bd, 0, base, [], fns) }
    Priv(bd) => { return gen_stmts(bd, 0, base, [], fns) }
    Commit(bd) => { return gen_stmts(bd, 0, base, [], fns) }
    Using(caps, bd) => { return gen_stmts(bd, 0, base, [], fns) }
    If(c, tb, eb) => { return gen_if(c, tb, eb, base, fns) }
    While(c, wb) => { return gen_while(c, wb, base, fns) }
    Match(scrut, arms) => { return gen_match(scrut, arms, base, fns) }
    FnDef(fname, ps, body) => { return dead_code() }   # handled at program level
    Prog(ss) => { return dead_code() }
    Fetch(src) => { return dead_code() }
    Extract(ty, e, conf) => { return dead_code() }
    VarRef(nm) => { return dead_code() }
    IntLit(v) => { return dead_code() }
    RecLit(fnames, fvals) => { return dead_code() }
    FieldAcc(rec, fname) => { return dead_code() }
    MapLit(kexprs, vexprs) => { return dead_code() }
    IndexAcc(cont, idx) => { return dead_code() }
    ListLit(elems) => { return dead_code() }
    TypeDecl(tname, vnames, arities) => { return dead_code() }
    Import(mname) => { return dead_code() }
    Grant(names, mods) => { return dead_code() }
    StrLit(sv) => { return dead_code() }
    BoolLit(bv) => { return dead_code() }
    Budget(n) => { return dead_code() }
    Allow(kinds) => { return dead_code() }
  }
}

# if cond { then } else { else }
#   condc | JFALSE l_else | thenc | JUMP l_end | elsec
fn gen_if(c, tb, eb, base, fns) {
  let condc = gen_expr(c, fns)
  let clen = len(condc)
  let then_base = base + clen + 1                 # after JFALSE
  let thenc = gen_stmts(tb, 0, then_base, [], fns)
  let else_base = then_base + len(thenc) + 1      # after JUMP
  let elsec = gen_stmts(eb, 0, else_base, [], fns)
  let l_end = else_base + len(elsec)
  return concat(concat(concat(append(condc, IJFalse(else_base)), thenc),
                       [IJump(l_end)]), elsec)
}

# while cond { body }
#   l_start: condc | JFALSE l_end | bodyc | JUMP l_start
fn gen_while(c, wb, base, fns) {
  let condc = gen_expr(c, fns)
  let clen = len(condc)
  let body_base = base + clen + 1                 # after JFALSE
  let bodyc = gen_stmts(wb, 0, body_base, [], fns)
  let l_end = body_base + len(bodyc) + 1          # after JUMP
  return concat(concat(append(condc, IJFalse(l_end)), bodyc), [IJump(base)])
}

# match scrut { Pat(binds) => { body } ... }
#   store scrut in a temp (unique per match: "__m<base>"), then per arm:
#     LOAD tmp | TAG | PUSH pname | == | JFALSE next
#     (LOAD tmp | PAYLOAD i | STORE b)*   | body | JUMP end
#   a `_` arm is the body alone. Jump targets are absolute (base threaded).
# Each arm body is generated ONCE (a partial = check+binds+body, without the
# trailing JUMP-to-end). Positions/JFALSE targets are known during that single
# pass; only the JUMP-to-end target (`lend`) needs the total length, so it is
# appended afterward. This avoids the 2^(nesting-depth) blow-up of generating
# each arm body once for its length and once for its code.
fn gen_match(scrut, arms, base, fns) {
  let tmp = "__m" + int_str(base)
  let scrutc = append(gen_expr(scrut, fns), IStore(tmp))
  let armbase = base + len(scrutc)
  let built = build_arms(arms, 0, tmp, armbase, [], fns)
  return concat(scrutc, assemble_arms(built.parts, 0, built.lend, []))
}

# -> { parts: [ {code, hasjump} ], lend: <position after all arms> }
fn build_arms(arms, i, tmp, pos, acc, fns) {
  if i >= len(arms) { return {parts: acc, lend: pos} }
  else {
    let arm = arms[i]
    if arm.pname == "_" {
      let bodyc = gen_stmts(arm.body, 0, pos, [], fns)
      return build_arms(arms, i + 1, tmp, pos + len(bodyc),
                        append(acc, {code: bodyc, hasjump: 0}), fns)
    } else {
      let nb = len(arm.binds)
      let bb = pos + 5 + 3 * nb
      let bodyc = gen_stmts(arm.body, 0, bb, [], fns)
      let nextarm = pos + 5 + 3 * nb + len(bodyc) + 1
      let check = [ILoad(tmp), ITag, IPushS(arm.pname), IBinop("=="), IJFalse(nextarm)]
      let bindc = gen_binds(tmp, arm.binds, 0, [])
      let part = {code: concat(concat(check, bindc), bodyc), hasjump: 1}
      return build_arms(arms, i + 1, tmp, nextarm, append(acc, part), fns)
    }
  }
}

fn assemble_arms(parts, i, lend, acc) {
  if i >= len(parts) { return acc }
  else {
    let p = parts[i]
    if p.hasjump == 1 {
      return assemble_arms(parts, i + 1, lend, concat(acc, append(p.code, IJump(lend))))
    } else {
      return assemble_arms(parts, i + 1, lend, concat(acc, p.code))
    }
  }
}

fn gen_binds(tmp, binds, i, acc) {
  if i >= len(binds) { return acc }
  else {
    return gen_binds(tmp, binds, i + 1,
                     concat(acc, [ILoad(tmp), IPayload(i), IStore(binds[i])]))
  }
}

# --- codegen: program -> chunks -----------------------------------------
fn gen_program(tree) {
  match tree {
    Prog(ss) => {
      let fns = collect_fns(ss, 0, [])          # all top-level function names
      let fnchunks = gen_fns(ss, 0, [], fns)
      let topcode = gen_top(ss, 0, 0, [], fns)
      return append(fnchunks, Chunk("", topcode, []))
    }
    _ => { return dead_chunks() }
  }
}

fn dead_chunks() { return [Chunk("", [IRet], [])] }

fn collect_fns(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(nm, ps, body) => { return collect_fns(ss, i + 1, append(acc, nm)) }
      _ => { return collect_fns(ss, i + 1, acc) }
    }
  }
}

fn gen_fns(ss, i, acc, fns) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(nm, ps, body) => {
        return gen_fns(ss, i + 1, append(acc, Chunk(nm, gen_fn_body(body, fns), ps)), fns)
      }
      _ => { return gen_fns(ss, i + 1, acc, fns) }
    }
  }
}

fn gen_fn_body(body, fns) {
  return append(append(gen_stmts(body, 0, 0, [], fns), IPushNull), IRet)
}

fn gen_top(ss, i, base, acc, fns) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(nm, ps, body) => { return gen_top(ss, i + 1, base, acc, fns) }  # own chunk
      TypeDecl(tname, vnames, arities) => { return gen_top(ss, i + 1, base, acc, fns) }
      Import(mname) => { return gen_top(ss, i + 1, base, acc, fns) }
      Grant(names, mods) => { return gen_top(ss, i + 1, base, acc, fns) }
      _ => {
        let code = gen_stmt(ss[i], base + len(acc), fns)
        return gen_top(ss, i + 1, base, concat(acc, code), fns)
      }
    }
  }
}

# --- serialize chunks -> the native VM's JSON document ------------------
# JSON-escape a string (backslash first, then quote, then control chars) so that
# string literals containing " \ newline tab serialize into valid JSON.
fn json_escape(s) {
  return replace(replace(replace(replace(s, "\\", "\\\\"), "\"", "\\\""), "\n", "\\n"), "\t", "\\t")
}
fn dq(s) { return "\"" + json_escape(s) + "\"" }

fn ins_json(ins) {
  match ins {
    IPushI(v) => { return "[" + dq("PUSH") + "," + int_str(v) + "]" }
    IPushB(b) => { return "[" + dq("PUSH") + "," + b + "]" }
    IPushNull => { return "[" + dq("PUSH") + ",null]" }
    IStore(nm) => { return "[" + dq("STORE") + "," + dq(nm) + "]" }
    ILoad(nm) => { return "[" + dq("LOAD") + "," + dq(nm) + "]" }
    IFetch(src) => { return "[" + dq("FETCH") + "," + dq(src) + "]" }
    IExtract(ty) => { return "[" + dq("EXTRACT") + "," + dq(ty) + "]" }
    IEffect(nm, argc) => { return "[" + dq("EFFECT") + "," + dq(nm) + "," + int_str(argc) + "]" }
    IBuiltin(nm, argc) => { return "[" + dq("BUILTIN") + "," + dq(nm) + "," + int_str(argc) + "]" }
    ICall(nm, argc) => { return "[" + dq("CALL") + "," + dq(nm) + "," + int_str(argc) + "]" }
    ICallV(argc) => { return "[" + dq("CALLV") + "," + int_str(argc) + "]" }
    IPushFn(nm) => { return "[" + dq("PUSHFN") + "," + dq(nm) + "]" }
    IRet => { return "[" + dq("RET") + "]" }
    IJump(t) => { return "[" + dq("JUMP") + "," + int_str(t) + "]" }
    IJFalse(t) => { return "[" + dq("JFALSE") + "," + int_str(t) + "]" }
    IBinop(op) => { return "[" + dq("BINOP") + "," + dq(op) + "]" }
    IMakeRec(fnames) => { return "[" + dq("MAKEREC") + ",[" + strlist_json(fnames, 0) + "]]" }
    IField(fname) => { return "[" + dq("FIELD") + "," + dq(fname) + "]" }
    IMakeList(n) => { return "[" + dq("MAKELIST") + "," + int_str(n) + "]" }
    IMakeMap(n) => { return "[" + dq("MAKEMAP") + "," + int_str(n) + "]" }
    IIndex => { return "[" + dq("INDEX") + "]" }
    IPushS(s) => { return "[" + dq("PUSH") + "," + dq(s) + "]" }
    IMakeEnum(nm, argc) => { return "[" + dq("MAKEENUM") + "," + dq(nm) + "," + int_str(argc) + "]" }
    ITag => { return "[" + dq("TAG") + "]" }
    IPayload(idx) => { return "[" + dq("PAYLOAD") + "," + int_str(idx) + "]" }
    IPop => { return "[" + dq("POP") + "]" }
  }
}

fn ins_list_json(inss, i) {
  if i >= len(inss) { return "" }
  else {
    if i == 0 { return ins_json(inss[i]) + ins_list_json(inss, i + 1) }
    else { return "," + ins_json(inss[i]) + ins_list_json(inss, i + 1) }
  }
}

fn strlist_json(xs, i) {
  if i >= len(xs) { return "" }
  else {
    if i == 0 { return dq(xs[i]) + strlist_json(xs, i + 1) }
    else { return "," + dq(xs[i]) + strlist_json(xs, i + 1) }
  }
}

fn chunk_json(ch) {
  match ch {
    Chunk(cn, instrs, params) => {
      return dq(cn) + ":{" + dq("instrs") + ":[" + ins_list_json(instrs, 0) + "],"
           + dq("params") + ":[" + strlist_json(params, 0) + "]}"
    }
  }
}

fn chunks_json(chunks, i) {
  if i >= len(chunks) { return "" }
  else {
    if i == 0 { return chunk_json(chunks[i]) + chunks_json(chunks, i + 1) }
    else { return "," + chunk_json(chunks[i]) + chunks_json(chunks, i + 1) }
  }
}

fn serialize(chunks) {
  return "{" + dq("chunks") + ":{" + chunks_json(chunks, 0) + "}}"
}

# --- runtime domains ----------------------------------------------------
# Emit a `domains` map so the VM can validate `extract<T>` output at runtime: for
# each NULLARY enum `type T = A | B | ...`, the closed-type domain is its variant
# tags. Payload-carrying enums are skipped (extract supports nullary enums only).
fn all_nullary(arities, i) {
  if i >= len(arities) { return true }
  else { if arities[i] == 0 { return all_nullary(arities, i + 1) } else { return false } }
}
fn dom_entries(stmts, i, acc) {
  if i >= len(stmts) { return acc }
  else {
    match stmts[i] {
      TypeDecl(tname, vnames, arities) => {
        if all_nullary(arities, 0) {
          return dom_entries(stmts, i + 1, append(acc, dq(tname) + ":[" + strlist_json(vnames, 0) + "]"))
        } else { return dom_entries(stmts, i + 1, acc) }
      }
      _ => { return dom_entries(stmts, i + 1, acc) }
    }
  }
}
fn commajoin(xs, i) {
  if i >= len(xs) { return "" }
  else {
    if i == 0 { return xs[i] + commajoin(xs, i + 1) }
    else { return "," + xs[i] + commajoin(xs, i + 1) }
  }
}
fn serialize2(chunks, stmts) {
  return "{" + dq("chunks") + ":{" + chunks_json(chunks, 0) + "}," + dq("domains") + ":{" + commajoin(dom_entries(stmts, 0, []), 0) + "}}"
}

fn compile(src) {
  let tree = parse_program(lex(src))
  match tree {
    Prog(ss) => { return serialize2(gen_program(tree), ss) }
    _ => { return serialize(gen_program(tree)) }
  }
}

# --- module resolution --------------------------------------------------
# Resolve a program's `import`s (transitively, dedup) by loading each module's
# source via the trusted `loadSource` capability, then flat-merge every module's
# definitions ahead of the main program's statements — the same model as the
# Python toolchain's load_imports. `loadSource(name)` returns the module source
# (the native VM makes an input capability arg-sensitive when given a map).
type IR = IR(loaded, defs)

fn prog_stmts(tree) {
  match tree {
    Prog(ss) => { return ss }
    _ => { return [tree] }   # never reached (parse_program always yields Prog)
  }
}

fn collect_imports(stmts, i, loaded, defs) {
  if i >= len(stmts) { return IR(loaded, defs) }
  else {
    match stmts[i] {
      Import(m) => {
        if includes(loaded, m) { return collect_imports(stmts, i + 1, loaded, defs) }
        else {
          let modstmts = prog_stmts(parse_program(lex(loadSource(m))))
          match collect_imports(modstmts, 0, append(loaded, m), defs) {
            IR(loaded2, defs2) => {
              return collect_imports(stmts, i + 1, loaded2, concat(defs2, modstmts))
            }
          }
        }
      }
      _ => { return collect_imports(stmts, i + 1, loaded, defs) }
    }
  }
}

fn resolve_all(mainsrc) {
  let mainstmts = prog_stmts(parse_program(lex(mainsrc)))
  match collect_imports(mainstmts, 0, [], []) {
    IR(loaded, defs) => { return concat(defs, mainstmts) }
  }
}

fn compile_resolved(src) {
  let stmts = resolve_all(src)
  return serialize2(gen_program(Prog(stmts)), stmts)
}
