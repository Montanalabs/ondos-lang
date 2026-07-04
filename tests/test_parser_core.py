import pytest

from eidos import ast
from eidos.types import STR, one_of
from eidos.parser import parse, Program, _resolve_type
from eidos.lexer import EidosSyntaxError


def test_let_binding_of_fetch():
    prog = parse("let page = fetch<web>")
    assert isinstance(prog, Program)
    assert prog.sinks == frozenset()
    assert prog.body == [ast.Let("page", ast.TaintSource("web", STR))]


def test_string_and_int_literals():
    prog = parse('let a = "hi"')
    assert prog.body == [ast.Let("a", ast.Literal("hi", STR))]
    prog2 = parse("let n = 100")
    from eidos.types import INT
    assert prog2.body == [ast.Let("n", ast.Literal(100, INT))]


def test_bare_var_expression():
    prog = parse("page")
    assert prog.body == [ast.Var("page")]


def test_resolve_type_open_vs_closed():
    assert _resolve_type("str") is STR
    assert _resolve_type("FileId") == one_of("FileId")


def test_missing_name_after_let_is_syntax_error():
    with pytest.raises(EidosSyntaxError):
        parse("let = fetch<web>")
