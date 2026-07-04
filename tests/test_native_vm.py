"""The native (Rust) bytecode VM — the self-hosting rung that removes Python
from *execution*. Differential test: a checked Eidos program compiled to bytecode
must produce an identical effect trace on the Python VM and the native VM.

Skips cleanly if the Rust toolchain isn't available.
"""
import json
import os
import shutil
import subprocess

import pytest

from eidos.bytecode import compile_source, run_bytecode, _Enum, _FnRef
from eidos.bytecode_json import payload

_HERE = os.path.dirname(__file__)
_ROOT = os.path.join(_HERE, "..")
_VM_DIR = os.path.join(_ROOT, "native-vm")
_EX = os.path.join(_ROOT, "examples")


def _build_binary():
    if shutil.which("cargo") is None:
        return None
    r = subprocess.run(["cargo", "build", "--release"], cwd=_VM_DIR,
                       capture_output=True, text=True)
    if r.returncode != 0:
        return None
    path = os.path.join(_VM_DIR, "target", "release", "eidos")
    return path if os.path.exists(path) else None


_BIN = _build_binary()
pytestmark = pytest.mark.skipif(_BIN is None, reason="Rust toolchain unavailable")


def _pyval(v):
    if isinstance(v, bool):
        return v
    if isinstance(v, (int, str)) or v is None:
        return v
    if isinstance(v, list):
        return [_pyval(x) for x in v]
    if isinstance(v, dict):
        return {k: _pyval(x) for k, x in v.items()}
    if isinstance(v, _Enum):
        return {"$enum": v.tag, "payloads": [_pyval(x) for x in v.payloads]}
    if isinstance(v, _FnRef):
        return {"$fn": v.name}
    return v


def _py_trace(chunks, caps):
    trace, _ = run_bytecode(chunks, capabilities=caps)
    return [[n, [_pyval(a) for a in args]] for n, args in trace]


def _native_trace(chunks, inputs=None):
    r = subprocess.run([_BIN, "run-bytecode"], input=payload(chunks, inputs=inputs),
                       capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    return json.loads(r.stdout)["trace"]


def _diff(src, *, inputs=None, resolver=None):
    """Compile once; assert the Python and native VMs agree on the trace."""
    chunks = compile_source(src, resolver=resolver)
    caps = {}
    for name in (inputs or {}):
        caps[name] = (lambda a, val=inputs[name]: val)
    # any effect not given an input return value yields None (like the native VM)
    caps.setdefault("emit", lambda a: None)
    caps.setdefault("send", lambda a: None)
    caps.setdefault("delete", lambda a: None)
    caps.setdefault("log", lambda a: None)
    pt = _py_trace(chunks, caps)
    nt = _native_trace(chunks, inputs=inputs)
    assert pt == nt, f"trace mismatch:\n python={pt}\n native={nt}"
    return nt


# --- core language differential tests -----------------------------------

def test_arithmetic_and_precedence():
    assert _diff("grant emit\nprivileged { emit(1 + 2 * 3) }\n") == [["emit", [7]]]


def test_string_concat():
    assert _diff('grant emit\nprivileged { emit("a" + "b") }\n') == [["emit", ["ab"]]]


def test_recursion_fold():
    src = ("grant emit\n"
           "fn sum(xs,i){ if i==len(xs){return 0} else {return xs[i]+sum(xs,i+1)} }\n"
           "privileged { emit(sum([10,20,30],0)) }\n")
    assert _diff(src) == [["emit", [60]]]


def test_records_and_fields():
    src = ('grant emit\nlet r = {kind:"IDENT", value:"x"}\n'
           'privileged { emit(r.kind + " " + r.value) }\n')
    assert _diff(src) == [["emit", ["IDENT x"]]]


def test_enums_match_and_while_mutation():
    src = ("grant emit\n"
           "type Expr = Num(n) | Add(a,b)\n"
           "fn eval(e){ match e { Num(n) => { return n } Add(a,b) => { return eval(a)+eval(b) } } }\n"
           "let total = 0\n"
           "let i = 0\n"
           "while i < 3 { total = total + i  i = i + 1 }\n"
           "privileged { emit(eval(Add(Num(4), Num(5))))  emit(total) }\n")
    assert _diff(src) == [["emit", [9]], ["emit", [3]]]


def test_builtins_strings():
    src = ('grant emit\n'
           'privileged { emit(substring("hello", 1, 4))  emit(to_upper("hi")) }\n')
    assert _diff(src) == [["emit", ["ell"]], ["emit", ["HI"]]]


# --- the payoff: the self-hosted checker runs natively ------------------

def _resolver(name):
    p = os.path.join(_EX, name + ".do")
    if os.path.exists(p):
        with open(p) as f:
            return f.read()
    return None


_CHECKER_PROGRAMS = [
    ("let d = fetch<web>\nprivileged { send(d) }\n", "UNSAFE"),
    ("let d = fetch<web>\nquarantined { let v = extract<Id>(d) }\nprivileged { send(v) }\n", "SAFE"),
    ("let d = fetch<web>\nlet e = d\nprivileged { send(e) }\n", "UNSAFE"),
    ("let a = fetch<db>\nprivileged { delete(a) }\n", "UNSAFE"),
]


def test_self_hosted_checker_runs_on_native_vm():
    with open(os.path.join(_EX, "checker2.do")) as f:
        checker_src = f.read()
    for prog, expected in _CHECKER_PROGRAMS:
        trace = _diff(checker_src, inputs={"loadSource": prog}, resolver=_resolver)
        verdict = next(a[0] for n, a in trace if n == "emit")
        assert verdict == expected, prog


_COMPILER_PROGRAMS = [
    # (source parsed by the self-hosted compiler,  equivalent grant-prefixed
    #  source the Python compiler checks for the baseline,  sources for fetch)
    ("let n = 42\nprivileged { send(n) }\n",
     "grant send\nlet n = 42\nprivileged { send(n) }\n", None),
    ("let x = fetch<config>\nquarantined { let y = extract<Id>(x) }\nprivileged { send(y) }\n",
     "grant send\nlet x = fetch<config>\nquarantined { let y = extract<Id>(x) }\nprivileged { send(y) }\n",
     {"config": "CFG"}),
]


_COMPILER_FN_PROGRAMS = [
    # recursion + if/else + arithmetic + comparison
    ("fn fib(n) { if n < 2 { return n } else { return fib(n-1) + fib(n-2) } }\n"
     "privileged { send(fib(10)) }\n",
     "grant send\nfn fib(n) { if n < 2 { return n } else { return fib(n-1) + fib(n-2) } }\n"
     "privileged { send(fib(10)) }\n", None),
    # while loop + mutation + assignment
    ("let total = 0\nlet i = 0\nwhile i < 5 { total = total + i  i = i + 1 }\n"
     "privileged { send(total) }\n",
     "grant send\nlet total = 0\nlet i = 0\nwhile i < 5 { total = total + i  i = i + 1 }\n"
     "privileged { send(total) }\n", None),
    # records: literal + field access, incl. a record passed to a function
    ("let r = {kind: 10, value: 20}\nprivileged { send(r.value) }\n",
     "grant send\nlet r = {kind: 10, value: 20}\nprivileged { send(r.value) }\n", None),
    ("fn snd(p) { return p.b }\nlet r = {a: 1, b: 42}\nprivileged { send(snd(r)) }\n",
     "grant send\nfn snd(p) { return p.b }\nlet r = {a: 1, b: 42}\nprivileged { send(snd(r)) }\n", None),
    # lists, maps, and indexing
    ("let xs = [10, 20, 30]\nprivileged { send(xs[1]) }\n",
     "grant send\nlet xs = [10, 20, 30]\nprivileged { send(xs[1]) }\n", None),
    ("let m = map{1: 100, 2: 200}\nprivileged { send(m[2]) }\n",
     "grant send\nlet m = map{1: 100, 2: 200}\nprivileged { send(m[2]) }\n", None),
    ("fn third(ys) { return ys[2] }\nlet xs = [5, 6, 7]\nprivileged { send(third(xs)) }\n",
     "grant send\nfn third(ys) { return ys[2] }\nlet xs = [5, 6, 7]\nprivileged { send(third(xs)) }\n", None),
    # enums, variant construction, and match (lowered to TAG/PAYLOAD/jumps)
    ("type Color = Red | Green | Blue\nfn num(c) { match c { Red => { return 1 } Green => { return 2 } Blue => { return 3 } } }\nprivileged { send(num(Green)) }\n",
     "grant send\ntype Color = Red | Green | Blue\nfn num(c) { match c { Red => { return 1 } Green => { return 2 } Blue => { return 3 } } }\nprivileged { send(num(Green)) }\n", None),
    ("type Expr = Num(n) | Add(a, b)\nfn eval(e) { match e { Num(n) => { return n } Add(a, b) => { return eval(a) + eval(b) } } }\nprivileged { send(eval(Add(Num(3), Add(Num(4), Num(5))))) }\n",
     "grant send\ntype Expr = Num(n) | Add(a, b)\nfn eval(e) { match e { Num(n) => { return n } Add(a, b) => { return eval(a) + eval(b) } } }\nprivileged { send(eval(Add(Num(3), Add(Num(4), Num(5))))) }\n", None),
    # grants parse now (with modifiers), so target == baseline
    ("grant send\ntype Expr = Num(n) | Add(a, b)\nfn eval(e) { match e { Num(n) => { return n } Add(a, b) => { return eval(a) + eval(b) } } }\nprivileged { send(eval(Add(Num(10), Num(20)))) }\n",
     "grant send\ntype Expr = Num(n) | Add(a, b)\nfn eval(e) { match e { Num(n) => { return n } Add(a, b) => { return eval(a) + eval(b) } } }\nprivileged { send(eval(Add(Num(10), Num(20)))) }\n", None),
    ("grant send cost 2\nlet xs = [7, 8, 9]\nprivileged { send(xs[2]) }\n",
     "grant send cost 2\nlet xs = [7, 8, 9]\nprivileged { send(xs[2]) }\n", None),
]


def test_self_hosted_compiler_handles_functions_and_control_flow():
    """The self-hosted compiler (parser + codegen in Eidos) compiles function
    definitions, recursion, if/else, while loops, assignment, and infix
    operators — its bytecode behaves identically to the Python compiler's. This
    is what the SCC-fixpoint checker rewrite unblocked (the expanded parser was
    previously un-type-checkable)."""
    from eidos.parser import check_source
    compiler_src = _read_ex("compiler.do")
    check_source(compiler_src, resolver=_resolver)
    compiler_chunks = compile_source(compiler_src, resolver=_resolver)
    for target, baseline_src, sources in _COMPILER_FN_PROGRAMS:
        r = subprocess.run([_BIN, "run-bytecode"], input=payload(compiler_chunks,
                           inputs={"loadSource": target}), capture_output=True, text=True)
        assert r.returncode == 0, r.stderr
        target_bc = next(a[0] for n, a in json.loads(r.stdout)["trace"] if n == "emit")
        doc = json.loads(target_bc)
        if sources:
            doc["sources"] = sources
        r2 = subprocess.run([_BIN, "run-bytecode"], input=json.dumps(doc), capture_output=True, text=True)
        assert r2.returncode == 0, r2.stderr
        self_hosted = json.loads(r2.stdout)["trace"]
        baseline_chunks = compile_source(baseline_src)
        rb = subprocess.run([_BIN, "run-bytecode"], input=payload(baseline_chunks, sources=sources),
                            capture_output=True, text=True)
        assert self_hosted == json.loads(rb.stdout)["trace"], target


def test_self_hosted_compiler_matches_python_compiler():
    """The compiler written in Eidos (examples/compiler.do), run on the native
    VM, emits bytecode whose behaviour matches the Python compiler's. Python
    only performs the one-time bootstrap of compiling the Eidos compiler; the
    actual compile + run happen with no Python in the loop."""
    from eidos.parser import check_source
    compiler_src = _read_ex("compiler.do")
    check_source(compiler_src, resolver=_resolver)                     # bootstrap gate
    compiler_chunks = compile_source(compiler_src, resolver=_resolver)  # bootstrap compile

    for target, baseline_src, sources in _COMPILER_PROGRAMS:
        # (a) run the Eidos compiler ON THE NATIVE VM to compile the target
        r = subprocess.run([_BIN, "run-bytecode"], input=payload(compiler_chunks,
                           inputs={"loadSource": target}), capture_output=True, text=True)
        assert r.returncode == 0, r.stderr
        target_bc = next(a[0] for n, a in json.loads(r.stdout)["trace"] if n == "emit")
        # (b) run that emitted bytecode ON THE NATIVE VM
        doc = json.loads(target_bc)
        if sources:
            doc["sources"] = sources
        r2 = subprocess.run([_BIN, "run-bytecode"], input=json.dumps(doc), capture_output=True, text=True)
        assert r2.returncode == 0, r2.stderr
        self_hosted = json.loads(r2.stdout)["trace"]
        # (c) baseline: the Python compiler on the same program
        baseline_chunks = compile_source(baseline_src)
        rb = subprocess.run([_BIN, "run-bytecode"], input=payload(baseline_chunks, sources=sources),
                            capture_output=True, text=True)
        baseline = json.loads(rb.stdout)["trace"]
        assert self_hosted == baseline, f"{target!r}: {self_hosted} != {baseline}"


def _read_ex(name):
    with open(os.path.join(_EX, name)) as f:
        return f.read()


def test_cli_emit_bytecode_pipes_to_native_vm(tmp_path):
    # `eidos emit-bytecode f.do` must emit a complete, VM-runnable document.
    from eidos.cli import cmd_emit_bytecode
    import contextlib
    import io
    prog = tmp_path / "fib.do"
    prog.write_text("grant emit\n"
                    "fn fib(n){ if n < 2 { return n } else { return fib(n-1)+fib(n-2) } }\n"
                    "privileged { emit(fib(10)) }\n")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = cmd_emit_bytecode([str(prog)])
    assert rc == 0
    doc = json.loads(buf.getvalue())
    assert "chunks" in doc
    r = subprocess.run([_BIN, "run-bytecode"], input=buf.getvalue(), capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    assert json.loads(r.stdout)["trace"] == [["emit", [55]]]  # fib(10)
