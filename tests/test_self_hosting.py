"""Self-hosting progress: parenthesized grouping + a lexer for Eidos WRITTEN IN
EIDOS that tokenizes Eidos source correctly."""
import os
from eidos.parser import check_source
from eidos.runtime import run_source

_LEXER = os.path.join(os.path.dirname(__file__), "..", "examples", "lexer.do")


def test_parenthesized_grouping_overrides_precedence():
    assert run_source("let x = (1 + 2) * 3\n").env["x"] == 9
    assert run_source("let b = (1 == 1) or (2 == 3)\n").env["b"] is True


def test_eidos_lexer_typechecks():
    with open(_LEXER) as f:
        check_source(f.read())  # must not raise


def test_eidos_lexer_tokenizes_eidos_source():
    with open(_LEXER) as f:
        lexer_src = f.read()
    program = "grant delete\nlet id = 42\nprivileged { delete(id) }\n"
    emitted = []
    caps = {
        "loadSource": lambda a: program,
        "emit": lambda a: emitted.append(a[0]),
    }
    run_source(lexer_src, capabilities=caps)
    # count line then one line per token
    assert emitted[0] == "token count"
    assert emitted[1] == 13
    assert "IDENT grant" in emitted
    assert "INT 42" in emitted
    assert "PUNCT {" in emitted


_CHECKER = os.path.join(os.path.dirname(__file__), "..", "examples", "checker.do")


def _self_hosted_verdict(program, use_vm=False):
    with open(_CHECKER) as f:
        checker_src = f.read()
    out = []
    caps = {"loadSource": lambda a: program, "emit": lambda a: out.append(a[0])}
    if use_vm:
        from eidos.bytecode import compile_source, run_bytecode
        chunks = compile_source(checker_src)
        run_bytecode(chunks, capabilities=caps)
    else:
        run_source(checker_src, capabilities=caps)
    return out[0]


def _real_verdict(program):
    from eidos.errors import EidosTypeError
    try:
        check_source("grant send\ngrant delete\n" + program)
        return "SAFE"
    except EidosTypeError:
        return "UNSAFE"


_PROGRAMS = [
    "let d = fetch<web>\nprivileged { send(d) }\n",                         # UNSAFE
    "let d = fetch<web>\nquarantined { let v = extract<Id>(d) }\nprivileged { send(v) }\n",  # SAFE
    "let x = fetch<web>\nprivileged { delete(x) }\n",                       # UNSAFE
    "let a = fetch<web>\nquarantined { let b = extract<Id>(a) }\nprivileged { delete(b) }\n",  # SAFE
    'let d = fetch<web>\nif d == "go" { }\n',                             # UNSAFE (branch on tainted)
    'let d = fetch<web>\nquarantined { let v = extract<Id>(d) }\nif v == "go" { }\n',  # SAFE
]


def test_self_hosted_checker_agrees_with_reference():
    for p in _PROGRAMS:
        assert _self_hosted_verdict(p) == _real_verdict(p), p


def test_self_hosted_checker_agrees_on_the_bytecode_vm():
    for p in _PROGRAMS:
        assert _self_hosted_verdict(p, use_vm=True) == _real_verdict(p), p
