import pytest

from eidos import ast
from eidos.types import STR
from eidos.trust import Trusted, Tainted
from eidos.checker import Checker, Context, TypedValue
from eidos.errors import EidosTypeError


def test_literal_is_trusted():
    c = Checker()
    tv = c.check(ast.Literal("hello", STR), Context.TOP)
    assert tv == TypedValue(STR, Trusted())


def test_taint_source_is_tainted():
    c = Checker()
    tv = c.check(ast.TaintSource("web", STR), Context.TOP)
    assert tv == TypedValue(STR, Tainted("web"))


def test_let_binds_and_var_resolves():
    c = Checker()
    c.check_program([ast.Let("x", ast.Literal("hi", STR))])
    tv = c.check(ast.Var("x"), Context.TOP)
    assert tv.trust == Trusted()


def test_undefined_var_is_rejected():
    c = Checker()
    with pytest.raises(EidosTypeError):
        c.check(ast.Var("missing"), Context.TOP)


def test_privileged_context_cannot_touch_tainted_var():
    c = Checker()
    c.check_program([ast.Let("page", ast.TaintSource("web", STR))])
    with pytest.raises(EidosTypeError):
        c.check(ast.Var("page"), Context.PRIVILEGED)


def test_privileged_context_cannot_introduce_tainted_source():
    c = Checker()
    with pytest.raises(EidosTypeError):
        c.check(ast.TaintSource("web", STR), Context.PRIVILEGED)
