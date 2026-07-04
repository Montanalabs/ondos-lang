"""Consolidated compile-time guarantee suite (spec section 6.2 #5).

These tests are the executable form of Eidos's central claim: tainted data
can NEVER reach a sink. Every rejection here is a structural guarantee.
"""
import pytest

from eidos import ast
from eidos.types import STR, one_of
from eidos.trust import Trusted
from eidos.checker import Checker, TypedValue
from eidos.errors import EidosTypeError


def _checker():
    return Checker(sinks={"delete", "pay", "send"})


# --- the one safe path is accepted ------------------------------------

def test_GUARANTEE_safe_extracted_value_reaches_sink():
    c = _checker()
    c.check_program([
        ast.Let("page", ast.TaintSource("web", STR)),
        ast.QuarantinedBlock([
            ast.Let("id", ast.Extract(one_of("FileId"), ast.Var("page"))),
        ]),
        ast.PrivilegedBlock([
            ast.SinkCall("delete", [ast.Var("id")]),
        ]),
    ])
    # the only safe path through the boundary yields a trusted, closed value:
    assert c.env["id"] == TypedValue(one_of("FileId"), Trusted())


# --- every unsafe path is rejected ------------------------------------

def test_GUARANTEE_direct_tainted_to_sink_rejected():
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.Let("page", ast.TaintSource("web", STR)),
            ast.PrivilegedBlock([ast.SinkCall("delete", [ast.Var("page")])]),
        ])


def test_GUARANTEE_combined_tainted_to_sink_rejected():
    # trust join: trusted + tainted = tainted; must not reach a sink.
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.Let("p", ast.TaintSource("web", STR)),
            ast.Let("prefix", ast.Literal("hi ", STR)),
            ast.PrivilegedBlock([
                ast.SinkCall("send", [
                    ast.Combine(ast.Var("prefix"), ast.Var("p"), STR),
                ]),
            ]),
        ])


def test_GUARANTEE_open_type_extract_rejected():
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.Let("page", ast.TaintSource("web", STR)),
            ast.QuarantinedBlock([ast.Extract(STR, ast.Var("page"))]),
        ])


def test_GUARANTEE_sink_in_quarantine_rejected():
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.QuarantinedBlock([
                ast.SinkCall("pay", [ast.Literal(100, one_of("Amount"))]),
            ]),
        ])


def test_GUARANTEE_extract_outside_quarantine_rejected():
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.Let("page", ast.TaintSource("web", STR)),
            ast.Extract(one_of("FileId"), ast.Var("page")),
        ])


def test_GUARANTEE_privileged_block_nested_in_quarantine_rejected():
    # C1: quarantined code must not be able to summon a privileged sink.
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.QuarantinedBlock([
                ast.Let("id", ast.Extract(one_of("FileId"),
                                          ast.TaintSource("web", STR))),
                ast.PrivilegedBlock([ast.SinkCall("delete", [ast.Var("id")])]),
            ]),
        ])


def test_GUARANTEE_quarantine_nested_in_privileged_is_allowed():
    # The safe nesting direction: privileged code may drop into quarantine
    # to process tainted data, then act on the extracted trusted value.
    c = _checker()
    c.check_program([
        ast.Let("page", ast.TaintSource("web", STR)),
        ast.PrivilegedBlock([
            ast.QuarantinedBlock([
                ast.Let("id", ast.Extract(one_of("FileId"), ast.Var("page"))),
            ]),
            ast.SinkCall("delete", [ast.Var("id")]),
        ]),
    ])
    assert c.env["id"] == TypedValue(one_of("FileId"), Trusted())


def test_GUARANTEE_unregistered_sink_rejected():
    # I1: a sink name not granted as a capability must be rejected.
    with pytest.raises(EidosTypeError):
        _checker().check_program([
            ast.PrivilegedBlock([
                ast.SinkCall("not_a_registered_sink", [ast.Literal("x", STR)]),
            ]),
        ])
