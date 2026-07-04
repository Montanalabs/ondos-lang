import pytest

from eidos import ast
from eidos.types import INT
from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_list_literal_and_index():
    assert parse("let xs = [1, 2, 3]\n").body[0].value == ast.ListLit(
        [ast.Literal(1, INT), ast.Literal(2, INT), ast.Literal(3, INT)])
    assert parse("let x = xs[0]\n").body[0].value == ast.Index(
        ast.Var("xs"), ast.Literal(0, INT))


# --- runtime -------------------------------------------------------------

def test_list_and_index_evaluate():
    assert run_source("let xs = [1, 2, 3]\n").env["xs"] == [1, 2, 3]
    assert run_source("let x = [10, 20, 30][1]\n").env["x"] == 20


def test_element_type_flows_so_indexed_int_supports_arithmetic():
    assert run_source("let x = [1, 2][0] + 1\n").env["x"] == 2


# --- typing --------------------------------------------------------------

def test_indexing_a_non_list_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let x = "abc"[0]\n')


def test_non_int_index_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let xs = [1, 2]\nlet x = xs["a"]\n')


# --- conservative container-level taint ----------------------------------

def test_a_list_with_a_tainted_element_taints_the_whole_list():
    # one tainted element taints the list, so indexing yields a tainted value
    # that cannot reach a sink (sound, conservative).
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "let page = fetch<web>\n"
            "let xs = [page]\n"
            "privileged { delete(xs[0]) }\n"
        )


def test_a_fully_trusted_list_can_reach_a_sink():
    check_source(
        "grant log\n"
        'let xs = ["a", "b"]\n'
        "privileged { log(xs[0]) }\n"
    )
