"""Unary minus / negative integer literals (`-5`, `-x`)."""
from eidos.runtime import run_source


def _v(src):
    return run_source(src).env


def test_negative_literal():
    assert _v("let x = -5\n")["x"] == -5


def test_negate_variable():
    assert _v("let a = 7\nlet b = -a\n")["b"] == -7


def test_unary_minus_precedence():
    # binds tighter than *  ->  (-5) * 2 = -10
    assert _v("let x = -5 * 2\n")["x"] == -10


def test_subtracting_a_negative():
    assert _v("let x = 2 - -5\n")["x"] == 7


def test_negative_in_expression():
    assert _v("let xs = [-1, 0, 1]\nlet y = xs[0]\n")["y"] == -1
