import pytest

from eidos import ast
from eidos.types import STR, INT
from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_map_literal():
    assert parse('let m = map{"a": 1, "b": 2}\n').body[0].value == ast.MapLit(
        [(ast.Literal("a", STR), ast.Literal(1, INT)),
         (ast.Literal("b", STR), ast.Literal(2, INT))])


def test_parses_empty_map():
    assert parse("let m = map{}\n").body[0].value == ast.MapLit([])


def test_map_lookup_reuses_index_syntax():
    assert parse('let x = m["a"]\n').body[0].value == ast.Index(
        ast.Var("m"), ast.Literal("a", STR))


# --- runtime -------------------------------------------------------------

def test_map_and_lookup_evaluate():
    r = run_source('let m = map{"a": 1, "b": 2}\nlet x = m["b"]\n')
    assert r.env["m"] == {"a": 1, "b": 2}
    assert r.env["x"] == 2


def test_empty_map_evaluates():
    assert run_source("let m = map{}\n").env["m"] == {}


def test_int_keyed_map():
    assert run_source("let m = map{1: 10, 2: 20}\nlet x = m[2]\n").env["x"] == 20


def test_value_type_flows_through_lookup():
    # the looked-up value keeps its base type, so int arithmetic works
    assert run_source('let m = map{"n": 41}\nlet x = m["n"] + 1\n').env["x"] == 42


# --- typing --------------------------------------------------------------

def test_lookup_on_non_container_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let x = 5\nlet y = x["a"]\n')


# --- conservative container-level taint ----------------------------------

def test_a_map_with_a_tainted_value_taints_the_whole_map():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "let page = fetch<web>\n"
            'let m = map{"k": page}\n'
            'privileged { delete(m["k"]) }\n'
        )


def test_a_map_with_a_tainted_key_taints_the_whole_map():
    # a tainted key is just as dangerous as a tainted value (dynamic keying
    # means we cannot isolate which entry is safe) — conservative join.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "let evil = fetch<web>\n"
            'let m = map{evil: "safe"}\n'
            'privileged { delete(m["x"]) }\n'
        )


def test_a_fully_trusted_map_can_reach_a_sink():
    check_source(
        "grant log\n"
        'let m = map{"a": "hello"}\n'
        'privileged { log(m["a"]) }\n'
    )


def test_an_extracted_map_value_can_reach_a_sink():
    # the boundary crossing still works: extract a tainted lookup into a
    # closed type inside quarantine, then use it privileged.
    check_source(
        "grant log\n"
        "let page = fetch<web>\n"
        'let m = map{"k": page}\n'
        "quarantined { let v = extract<int>(m[\"k\"]) }\n"
    )
