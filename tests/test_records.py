import pytest

from eidos import ast
from eidos.types import STR, INT
from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_record_and_field_access():
    assert parse('let r = {name: "bob", age: 3}\n').body[0].value == ast.RecordLit(
        [("name", ast.Literal("bob", STR)), ("age", ast.Literal(3, INT))])
    assert parse("let n = r.name\n").body[0].value == ast.Field(
        ast.Var("r"), "name")


# --- runtime -------------------------------------------------------------

def test_record_and_field_evaluate():
    r = run_source('let r = {name: "bob", age: 3}\nlet n = r.name\n')
    assert r.env["r"] == {"name": "bob", "age": 3}
    assert r.env["n"] == "bob"


def test_field_type_flows():
    assert run_source("let r = {age: 41}\nlet a = r.age + 1\n").env["a"] == 42


# --- typing --------------------------------------------------------------

def test_missing_field_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let r = {name: "x"}\nlet y = r.age\n')


def test_field_on_non_record_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let x = 5\nlet y = x.foo\n')


# --- per-field taint -----------------------------------------------------

def test_trusted_field_of_a_mixed_record_reaches_a_sink():
    # the record has a tainted field, but the trusted field is still usable
    check_source(
        "grant log\n"
        'let r = {ok: "safe", bad: fetch<web>}\n'
        "privileged { log(r.ok) }\n"
    )


def test_tainted_field_cannot_reach_a_sink():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            'let r = {ok: "safe", bad: fetch<web>}\n'
            "privileged { log(r.bad) }\n"
        )
