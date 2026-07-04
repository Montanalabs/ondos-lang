import pytest

from eidos import ast
from eidos.types import INT, STR
from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing & precedence ------------------------------------------------

def test_parses_minus_and_star():
    assert parse("let r = 5 - 3\n").body[0].value == ast.Arith(
        "-", ast.Literal(5, INT), ast.Literal(3, INT))
    assert parse("let r = 2 * 4\n").body[0].value == ast.Arith(
        "*", ast.Literal(2, INT), ast.Literal(4, INT))


def test_star_binds_tighter_than_plus():
    # 1 + 2 * 3  ->  1 + (2 * 3)
    node = parse("let r = 1 + 2 * 3\n").body[0].value
    assert isinstance(node, ast.Combine)
    assert node.left == ast.Literal(1, INT)
    assert node.right == ast.Arith("*", ast.Literal(2, INT), ast.Literal(3, INT))


# --- runtime -------------------------------------------------------------

def test_integer_arithmetic_evaluates():
    assert run_source("let r = 2 + 3\n").env["r"] == 5
    assert run_source("let r = 10 - 4\n").env["r"] == 6
    assert run_source("let r = 3 * 4\n").env["r"] == 12
    assert run_source("let r = 1 + 2 * 3\n").env["r"] == 7


def test_plus_still_concatenates_strings():
    assert run_source('let r = "a" + "b"\n').env["r"] == "ab"


# --- typing --------------------------------------------------------------

def test_mixed_plus_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let r = "a" + 1\n')


def test_subtraction_requires_ints():
    with pytest.raises(EidosTypeError):
        check_source('let r = "a" - "b"\n')


# --- taint flows through arithmetic --------------------------------------

def test_tainted_arithmetic_cannot_reach_a_sink():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant pay\n"
            "let amount = fetch<web>\n"
            "privileged { pay(amount + 1) }\n"
        )


# --- arithmetic makes recursion useful (a real countdown) ----------------

COUNTDOWN = (
    "fn countdown(n) {\n"
    "  if n == 0 {\n"
    "    return 0\n"
    "  } else {\n"
    "    return countdown(n - 1)\n"
    "  }\n"
    "}\n"
)


def test_decrementing_recursion_runs():
    check_source(COUNTDOWN + "let r = countdown(3)\n")
    assert run_source(COUNTDOWN + "let r = countdown(3)\n").env["r"] == 0
