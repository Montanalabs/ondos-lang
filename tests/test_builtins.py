import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- runtime semantics ---------------------------------------------------

def test_len_of_string_list_map():
    assert run_source('let n = len("hello")\n').env["n"] == 5
    assert run_source("let n = len([1, 2, 3])\n").env["n"] == 3
    assert run_source('let n = len(map{"a": 1, "b": 2})\n').env["n"] == 2


def test_append_builds_a_new_list():
    assert run_source("let xs = append([1, 2], 3)\n").env["xs"] == [1, 2, 3]


def test_int_helpers():
    assert run_source("let a = abs(0 - 7)\n").env["a"] == 7
    assert run_source("let a = min(3, 9)\n").env["a"] == 3
    assert run_source("let a = max(3, 9)\n").env["a"] == 9
    assert run_source("let a = mod(17, 5)\n").env["a"] == 2


def test_len_result_is_an_int_usable_in_arithmetic():
    assert run_source('let n = len("ab") + 10\n').env["n"] == 12


def test_appended_list_keeps_element_type():
    # element type flows, so indexing the result supports int arithmetic
    assert run_source("let x = append([1, 2], 3)[0] + 5\n").env["x"] == 6


# --- builtins are pure (no privilege needed) -----------------------------

def test_builtin_usable_at_top_level_without_privilege():
    check_source("let n = len([1, 2, 3])\n")


def test_builtin_costs_no_budget():
    # a builtin inside a sink arg adds 0 to the cost; only the effect counts
    check_source(
        "grant log cost 1\n"
        "budget 1\n"
        'privileged { log(len("hi")) }\n'
    )


# --- type errors ---------------------------------------------------------

def test_len_of_int_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source("let n = len(5)\n")


def test_append_to_non_list_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let x = append("nope", 1)\n')


def test_abs_of_string_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source('let x = abs("nope")\n')


def test_wrong_arity_is_a_type_error():
    with pytest.raises(EidosTypeError):
        check_source("let x = len([1], [2])\n")


# --- consequence propagation (uniform) -----------------------------------

def test_trust_flows_through_a_builtin():
    # len of tainted data is tainted and cannot reach a sink
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "let page = fetch<web>\n"
            "privileged { log(len(page)) }\n"
        )


def test_confidence_flows_through_a_builtin():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log confidence 80\n"
            "let page = fetch<web>\n"
            "quarantined { let id = extract<int>(page) confidence 50 }\n"
            "privileged { log(abs(id)) }\n"   # min(50) = 50 < 80
        )


def test_builtin_over_trusted_data_reaches_a_sink():
    check_source(
        "grant log\n"
        'privileged { log(len("safe")) }\n'
    )
