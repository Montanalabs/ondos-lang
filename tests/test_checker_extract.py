import pytest

from eidos import ast
from eidos.types import STR, one_of
from eidos.trust import Trusted
from eidos.checker import Checker, Context, TypedValue
from eidos.errors import EidosTypeError


def test_extract_then_sink_is_the_safe_happy_path():
    c = Checker(sinks={"delete"})
    c.check_program([
        ast.Let("page", ast.TaintSource("web", STR)),
        ast.QuarantinedBlock([
            ast.Let("target", ast.Extract(one_of("FileId"), ast.Var("page"))),
        ]),
        ast.PrivilegedBlock([
            ast.SinkCall("delete", [ast.Var("target")]),
        ]),
    ])
    # the boundary produced a trusted, closed-typed value:
    assert c.env["target"] == TypedValue(one_of("FileId"), Trusted())


def test_extract_to_open_type_is_rejected():
    # Free-form text would let injected instructions cross — must be rejected.
    c = Checker()
    with pytest.raises(EidosTypeError):
        c.check_program([
            ast.Let("page", ast.TaintSource("web", STR)),
            ast.QuarantinedBlock([
                ast.Extract(STR, ast.Var("page")),
            ]),
        ])


def test_extract_outside_quarantine_is_rejected():
    c = Checker()
    with pytest.raises(EidosTypeError):
        c.check_program([
            ast.Let("page", ast.TaintSource("web", STR)),
            ast.Extract(one_of("FileId"), ast.Var("page")),
        ])
