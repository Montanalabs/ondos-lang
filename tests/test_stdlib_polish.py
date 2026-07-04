"""A `strings` stdlib module + more `lists` functions."""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def _env(src):
    return run_source(src).env


# --- strings module --------------------------------------------------------

def test_strings_join():
    assert _env('import strings\nlet s = join(["a", "b", "c"], "-")\n')["s"] \
        == "a-b-c"


def test_strings_join_empty():
    assert _env('import strings\nlet s = join([], ",")\n')["s"] == ""


def test_strings_is_empty():
    e = _env('import strings\nlet a = is_empty("")\nlet b = is_empty("x")\n')
    assert e["a"] is True and e["b"] is False


def test_strings_repeat():
    assert _env('import strings\nlet s = repeat("ab", 3)\n')["s"] == "ababab"


# --- lists additions -------------------------------------------------------

def test_lists_concat():
    assert _env("import lists\nlet r = concat([1, 2], [3, 4])\n")["r"] == \
        [1, 2, 3, 4]


def test_lists_first_last():
    e = _env("import lists\nlet a = first([9, 8, 7])\nlet b = last([9, 8, 7])\n")
    assert e["a"] == 9 and e["b"] == 7


def test_lists_product():
    assert _env("import lists\nlet p = product([1, 2, 3, 4])\n")["p"] == 24


# --- soundness -------------------------------------------------------------

def test_join_over_tainted_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "import strings\ngrant log\n"
            'let s = join(fetch<web>, ",")\n'
            "privileged { log(s) }\n"
        )
