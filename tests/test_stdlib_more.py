"""Expanded standard library: more `lists` functions + a `math` module.
Exercises modules, privacy, recursion, first-class functions, and builtins at
scale. All pure; the consequence system carries through automatically."""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def _env(src):
    return run_source(src).env


# --- lists additions -------------------------------------------------------

def test_reverse():
    assert _env("import lists\nlet r = reverse([1, 2, 3])\n")["r"] == [3, 2, 1]


def test_range():
    assert _env("import lists\nlet r = range(4)\n")["r"] == [0, 1, 2, 3]


def test_includes():
    e = _env("import lists\nlet a = includes([1, 2, 3], 2)\n"
             "let b = includes([1, 2, 3], 9)\n")
    assert e["a"] is True and e["b"] is False


def test_find_index():
    e = _env("import lists\nlet a = find_index([7, 8, 9], 8)\n"
             "let b = find_index([7, 8, 9], 1)\n")
    assert e["a"] == 1 and e["b"] == -1


def test_take_and_drop():
    e = _env("import lists\nlet a = take([1, 2, 3, 4], 2)\n"
             "let b = drop([1, 2, 3, 4], 2)\n")
    assert e["a"] == [1, 2] and e["b"] == [3, 4]


def test_any_and_all():
    src = ("import lists\n"
           "fn big(x) { return x >= 3 }\n"
           "let a = any(big, [1, 2, 3])\n"
           "let b = all(big, [1, 2, 3])\n"
           "let c = all(big, [3, 4, 5])\n")
    e = _env(src)
    assert e["a"] is True and e["b"] is False and e["c"] is True


# --- math module -----------------------------------------------------------

def test_math_pow_and_factorial():
    e = _env("import math\nlet p = pow(2, 10)\nlet f = factorial(5)\n")
    assert e["p"] == 1024 and e["f"] == 120


def test_math_gcd():
    assert _env("import math\nlet g = gcd(48, 36)\n")["g"] == 12


def test_math_even_odd_and_squares():
    e = _env("import math\n"
             "let a = is_even(4)\nlet b = is_odd(4)\n"
             "let s = square(6)\nlet c = cube(3)\n")
    assert e["a"] is True and e["b"] is False and e["s"] == 36 and e["c"] == 27


def test_math_max_min_of_list():
    e = _env("import math\nlet mx = max_of([3, 9, 2, 7])\n"
             "let mn = min_of([3, 9, 2, 7])\n")
    assert e["mx"] == 9 and e["mn"] == 2


# --- multi-module + soundness ----------------------------------------------

def test_two_modules_together():
    # Import both stdlib modules in one program.
    e = _env("import lists\nimport math\n"
             "let squares = map(square, range(4))\n")
    assert e["squares"] == [0, 1, 4, 9]


def test_stdlib_helpers_stay_private():
    # A new-module helper must not be callable from the importer.
    with pytest.raises(EidosTypeError):
        check_source("import math\nlet r = _pow_loop(2, 3, 1)\n")


def test_lists_over_tainted_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "import lists\ngrant log\n"
            "let r = reverse(fetch<web>)\n"
            "privileged { log(r) }\n"
        )
