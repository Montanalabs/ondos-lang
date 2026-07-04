"""Self-hosting, phase 2: a real recursive-descent PARSER for Eidos written in
Eidos (examples/eidos_ast.do), driven by examples/parser.do. Unlike the flat
token-scan checker.do, this reconstructs a genuine AST — block nesting and
variable structure — which the next phase (an AST-based checker) needs."""
import os

from eidos.runtime import run_source

_HERE = os.path.dirname(__file__)
_EX = os.path.join(_HERE, "..", "examples")


def _read(name):
    with open(os.path.join(_EX, name)) as f:
        return f.read()


def _resolver(name):
    # Our own module resolves from examples/; stdlib (lists/strings) falls back
    # automatically to the blessed library, so a miss here returns None.
    path = os.path.join(_EX, name + ".do")
    if os.path.exists(path):
        return _read(name + ".do")
    return None


def _parse_render(program, use_vm=False):
    driver = _read("parser.do")
    out = []
    caps = {"loadSource": lambda a: program, "emit": lambda a: out.append(a[0])}
    if use_vm:
        from eidos.bytecode import compile_source, run_bytecode
        chunks = compile_source(driver, resolver=_resolver)
        run_bytecode(chunks, capabilities=caps)
    else:
        run_source(driver, resolver=_resolver, capabilities=caps)
    return out[0]


def test_module_typechecks():
    from eidos.parser import check_source
    check_source(_read("parser.do"), resolver=_resolver)  # must not raise


def test_parses_the_injection_safe_pattern():
    prog = (
        "let d = fetch<web>\n"
        "quarantined { let v = extract<Id>(d) }\n"
        "privileged { send(v) }\n"
    )
    assert _parse_render(prog) == (
        "Prog[Let(d,Fetch(web)),"
        "Quar[Let(v,Extract(Id,Var(d)))],"
        "Priv[Call(send,Var(v))]]"
    )


def test_parses_nested_and_multiarg_calls():
    prog = (
        "let a = fetch<db>\n"
        "let b = a\n"
        "privileged { send(a, b) }\n"
    )
    assert _parse_render(prog) == (
        "Prog[Let(a,Fetch(db)),Let(b,Var(a)),"
        "Priv[Call(send,Var(a),Var(b))]]"
    )


def test_parser_backends_agree():
    # The self-hosted parser must produce the same AST on the tree-walker and
    # the bytecode VM (same discipline as the token-scan checker.do).
    prog = (
        "let d = fetch<web>\n"
        "quarantined { let v = extract<Id>(d) }\n"
        "privileged { send(v) }\n"
    )
    assert _parse_render(prog, use_vm=False) == _parse_render(prog, use_vm=True)


# --- the AST-based checker (checker2.do) --------------------------------

def _ast_verdict(program, use_vm=False):
    driver = _read("checker2.do")
    out = []
    caps = {"loadSource": lambda a: program, "emit": lambda a: out.append(a[0])}
    if use_vm:
        from eidos.bytecode import compile_source, run_bytecode
        chunks = compile_source(driver, resolver=_resolver)
        run_bytecode(chunks, capabilities=caps)
    else:
        run_source(driver, resolver=_resolver, capabilities=caps)
    return out[0]


def _real_verdict(program):
    from eidos.parser import check_source
    from eidos.errors import EidosTypeError
    try:
        check_source("grant send\ngrant delete\n" + program)
        return "SAFE"
    except EidosTypeError:
        return "UNSAFE"


def _tokenscan_verdict(program):
    # The older, flat token-scan self-hosted checker (examples/checker.do).
    checker = _read("checker.do")
    out = []
    caps = {"loadSource": lambda a: program, "emit": lambda a: out.append(a[0])}
    run_source(checker, resolver=_resolver, capabilities=caps)
    return out[0]


_SUBSET_PROGRAMS = [
    ("let d = fetch<web>\nprivileged { send(d) }\n", "UNSAFE"),
    ("let d = fetch<web>\nquarantined { let v = extract<Id>(d) }\nprivileged { send(v) }\n", "SAFE"),
    ("let d = fetch<web>\nlet e = d\nprivileged { send(e) }\n", "UNSAFE"),        # aliasing
    ("let d = fetch<web>\nquarantined { let v = extract<Id>(d) }\nlet w = v\nprivileged { send(w) }\n", "SAFE"),
    ("let a = fetch<db>\nlet b = 5\nprivileged { send(b) }\n", "SAFE"),
    ("let a = fetch<db>\nprivileged { delete(a) }\n", "UNSAFE"),
]


def test_ast_checker_matches_reference():
    for prog, expected in _SUBSET_PROGRAMS:
        assert _real_verdict(prog) == expected, prog          # sanity on the reference
        assert _ast_verdict(prog) == expected, prog


def test_ast_checker_matches_reference_on_vm():
    for prog, expected in _SUBSET_PROGRAMS:
        assert _ast_verdict(prog, use_vm=True) == expected, prog


def test_ast_checker_beats_token_scan_on_aliasing():
    # The concrete self-hosting win: a tainted value laundered through an alias
    # (`let e = d`) leaks to a sink. The reference and the AST checker both catch
    # it (UNSAFE); the flat token-scan checker.do does NOT — it never propagates
    # taint across an assignment, so it wrongly says SAFE.
    leak = "let d = fetch<web>\nlet e = d\nprivileged { send(e) }\n"
    assert _real_verdict(leak) == "UNSAFE"
    assert _ast_verdict(leak) == "UNSAFE"
    assert _tokenscan_verdict(leak) == "SAFE"   # the bug the AST checker fixes
