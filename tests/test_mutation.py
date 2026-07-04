"""Mutable bindings (`x = e`) + `while` loops with a loop trust fixpoint.

See docs/superpowers/specs/2026-06-30-eidos-mutation-while-design.md.
"""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_assignment_reassigns_variable():
    r = run_source("let x = 1\nx = 5\n")
    assert r.env["x"] == 5


def test_assign_to_undefined_is_rejected():
    # Assignment reassigns an existing binding; introducing one needs `let`.
    with pytest.raises(EidosTypeError):
        check_source("x = 5\n")


def test_while_counter_loop_computes():
    r = run_source(
        "let total = 0\n"
        "let i = 0\n"
        "while i < 5 {\n"
        "  total = total + i\n"
        "  i = i + 1\n"
        "}\n"
    )
    assert r.env["total"] == 10  # 0+1+2+3+4
    assert r.env["i"] == 5


def test_while_sum_over_list():
    r = run_source(
        "let xs = [10, 20, 30, 40]\n"
        "let total = 0\n"
        "let i = 0\n"
        "while i < len(xs) {\n"
        "  total = total + xs[i]\n"
        "  i = i + 1\n"
        "}\n"
    )
    assert r.env["total"] == 100


# --- loop trust fixpoint soundness -----------------------------------------

def test_taint_assigned_in_loop_escapes_and_is_blocked():
    # x becomes tainted inside the loop; the fixpoint makes it tainted after the
    # loop, so it cannot reach a sink.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            'let x = "safe"\n'
            "let i = 0\n"
            "while i < 3 {\n"
            "  x = fetch<web>\n"
            "  i = i + 1\n"
            "}\n"
            "privileged { log(x) }\n"
        )


def test_sink_inside_loop_sees_later_iteration_taint():
    # On iteration 1 x is trusted and log(x) would pass; the confirming
    # iteration re-checks the body with x tainted (from the prior iteration's
    # assignment) and rejects it. The load-bearing fixpoint guarantee.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            'let x = "safe"\n'
            "let i = 0\n"
            "while i < 3 {\n"
            "  privileged { log(x) }\n"
            "  x = fetch<web>\n"
            "  i = i + 1\n"
            "}\n"
        )


def test_loop_condition_that_becomes_tainted_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "let c = true\n"
            "let i = 0\n"
            "while c {\n"
            '  c = fetch<web> == "stop"\n'
            "  i = i + 1\n"
            "}\n"
        )


def test_assign_cannot_introduce_taint_in_privileged():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "privileged {\n"
            "  let x = 1\n"
            "  x = fetch<web>\n"
            "}\n"
        )


def test_loop_over_trusted_data_still_reaches_sink():
    # The dual: a loop that never taints a variable leaves it trusted, so it
    # reaches a sink (proves the fixpoint is precise, not blanket-tainting).
    check_source(
        "grant log\n"
        "let total = 0\n"
        "let i = 0\n"
        "while i < 5 {\n"
        "  total = total + i\n"
        "  i = i + 1\n"
        "}\n"
        "privileged { log(total) }\n"
    )


# --- cost -------------------------------------------------------------------

def test_pure_loop_under_budget_is_allowed():
    check_source(
        "grant log cost 1\n"
        "budget 5\n"
        "let i = 0\n"
        "while i < 100 { i = i + 1 }\n"
        "privileged { log(i) }\n"
    )


def test_effectful_loop_under_budget_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log cost 1\n"
            "budget 100\n"
            "let i = 0\n"
            "while i < 3 {\n"
            "  privileged { log(i) }\n"
            "  i = i + 1\n"
            "}\n"
        )


# --- composition with the other fixpoints ----------------------------------

def test_while_inside_recursion_composes():
    src = (
        "fn weird(n) {\n"
        "  let acc = 0\n"
        "  let i = 0\n"
        "  while i < 3 { acc = acc + 1  i = i + 1 }\n"
        "  if n == 0 { return acc } else { return acc + weird(n - 1) }\n"
        "}\n"
        "let r = weird(2)\n"
    )
    check_source(src)
    assert run_source(src).env["r"] == 9  # 3 per level, 3 levels


def test_loop_reassigning_a_function_value():
    src = (
        "fn fa() { return 1 }\n"
        "fn fb() { return 2 }\n"
        "let g = fa\n"
        "let i = 0\n"
        "while i < 1 { g = fb  i = i + 1 }\n"
        "let r = g()\n"
    )
    check_source("grant log\n" + src + "privileged { log(r) }\n")
    assert run_source(src).env["r"] == 2  # concrete: loop ran once -> g = fb


def test_loop_with_type_swapping_terminates():
    # Swapping two differently-typed vars each iteration could oscillate; the
    # fixpoint pins base types to the entry env, so it converges (no hang).
    check_source(
        "let a = 1\n"
        'let b = "x"\n'
        "let i = 0\n"
        "while i < 5 {\n"
        "  let t = a\n"
        "  a = b\n"
        "  b = t\n"
        "  i = i + 1\n"
        "}\n"
    )


# --- branch environment join (mutation exposed a latent if/match unsoundness) -

def test_taint_in_one_if_branch_taints_after_join():
    # x is tainted only in the THEN branch; after the if it must be treated
    # tainted (the branches are joined, not checked with sequential bleed-through).
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "let cond = true\n"
            'let x = "safe"\n'
            'if cond { x = fetch<web> } else { x = "safe2" }\n'
            "privileged { log(x) }\n"
        )


def test_let_leak_in_one_if_branch_taints_after_join():
    # The same hole via leaked block-lets (predates mutation): a `let x` in one
    # branch must not be laundered by the other branch's `let x`.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "let cond = true\n"
            'if cond { let x = fetch<web> } else { let x = "safe" }\n'
            "privileged { log(x) }\n"
        )


def test_taint_in_one_match_arm_taints_after_join():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "type C = A | B\n"
            'let x = "safe"\n'
            "let c = A\n"
            'match c { A => { x = fetch<web> } B => { x = "safe2" } }\n'
            "privileged { log(x) }\n"
        )


def _completes_within(fn, secs=10):
    import threading
    done = threading.Event()
    def work():
        try:
            fn()
        except Exception:
            pass
        finally:
            done.set()
    threading.Thread(target=work, daemon=True).start()
    return done.wait(secs)


def test_record_deepening_loop_terminates():
    # A loop that deepens a record's shape each iteration must not hang the
    # checker (structural-depth bound + fixpoint iteration cap guarantee this).
    assert _completes_within(
        lambda: check_source("let x = {a: 0}\nwhile false { x = {a: x} }\n"))


def test_record_deepening_recursion_terminates():
    # The recursion analogue: an ever-deepening argument must not hang the
    # checker (shape-depth bound keeps the descent chain short; a hard call-depth
    # backstop widens to a conservative tainted result).
    assert _completes_within(
        lambda: check_source("fn f(x) { return f({a: x}) }\nlet r = f({a: 0})\n"))
