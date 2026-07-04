import pytest

from eidos import ast
from eidos.types import STR, UNIT
from eidos.trust import Trusted
from eidos.checker import Checker, Context, TypedValue
from eidos.errors import EidosTypeError


def test_literal_argument_to_sink_is_allowed():
    c = Checker(sinks={"log"})
    result = c.check(
        ast.PrivilegedBlock([ast.SinkCall("log", [ast.Literal("hello", STR)])]),
        Context.TOP,
    )
    assert result == TypedValue(UNIT, Trusted())


def test_tainted_argument_to_sink_is_rejected():
    c = Checker(sinks={"delete"})
    with pytest.raises(EidosTypeError):
        c.check_program([
            ast.Let("page", ast.TaintSource("web", STR)),
            ast.PrivilegedBlock([
                ast.SinkCall("delete", [ast.Var("page")]),
            ]),
        ])


def test_sink_inside_quarantine_is_rejected():
    c = Checker(sinks={"delete"})
    with pytest.raises(EidosTypeError):
        c.check_program([
            ast.QuarantinedBlock([
                ast.SinkCall("delete", [ast.Literal("x", STR)]),
            ]),
        ])


def test_sink_at_top_level_is_rejected():
    c = Checker(sinks={"log"})
    with pytest.raises(EidosTypeError):
        c.check_program([
            ast.SinkCall("log", [ast.Literal("x", STR)]),
        ])
