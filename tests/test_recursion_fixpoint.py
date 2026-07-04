"""Recursion via ascending Kleene fixpoint (replaces conservative over-tainting).

See docs/superpowers/specs/2026-06-30-eidos-recursion-fixpoint-design.md.
"""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# A terminating recursion that branches on a trusted parameter and returns only
# trusted literals. Its result must converge to TRUSTED (not tainted) and so be
# admissible at a sink.
TRUSTED_LOOP = (
    "fn loop(flag) {\n"
    '  if flag == "stop" {\n'
    '    return "ok"\n'
    "  } else {\n"
    '    return loop("stop")\n'
    "  }\n"
    "}\n"
)


def test_trusted_recursion_result_reaches_sink():
    # The fixpoint seeds the recursive return at Trusted (bottom) and converges
    # to Trusted, so a trusted recursion can reach a privileged sink.
    check_source(
        "grant delete\n"
        + TRUSTED_LOOP
        + 'let r = loop("go")\n'
        + "privileged { delete(r) }\n"
    )


# --- soundness: taint must never be laundered through recursion ------------

# THE counterexample that forces keying the assumption by argument signature,
# not by function name. `f("trusted", 3)` actually returns the tainted `bad` at
# the base case (it has been threaded down through the `x` parameter), so the
# result MUST be tainted. A name-only assumption seeded at Trusted would check
# the body with the outer (trusted) `x` and wrongly converge to Trusted.
LAUNDER = (
    "fn f(x, n) {\n"
    "  if n == 0 {\n"
    "    return x\n"
    "  } else {\n"
    "    let bad = fetch<web>\n"
    "    return f(bad, n - 1)\n"
    "  }\n"
    "}\n"
)


def test_taint_through_arg_is_not_laundered():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            + LAUNDER
            + 'let r = f("trusted", 3)\n'
            + "privileged { delete(r) }\n"
        )


def test_recursion_returning_fetch_converges_tainted():
    # A base case that returns tainted data taints the whole recursion.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "fn f(n) { if n == 0 { return fetch<web> } else { return f(n - 1) } }\n"
            "let r = f(3)\n"
            "privileged { delete(r) }\n"
        )


# --- capstone: functional stdlib over trusted data -------------------------

SUM = (
    "fn sum(xs, i) {\n"
    "  if i == len(xs) {\n"
    "    return 0\n"
    "  } else {\n"
    "    return xs[i] + sum(xs, i + 1)\n"
    "  }\n"
    "}\n"
)


def test_functional_sum_over_trusted_list_reaches_sink():
    # The motivating case: a recursive fold over a TRUSTED list converges to a
    # trusted result (the recursive call has the same arg signature, hits the
    # Trusted assumption) and so may reach a sink.
    check_source(
        "grant log\n"
        + SUM
        + "let total = sum([10, 20, 30], 0)\n"
        + "privileged { log(total) }\n"
    )


def test_functional_sum_computes_correct_value():
    r = run_source(SUM + "let total = sum([10, 20, 30], 0)\n")
    assert r.env["total"] == 60


def test_functional_sum_over_tainted_list_is_blocked():
    # A fold over a TAINTED list converges tainted -> cannot reach a sink.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            + SUM
            + "let total = sum(fetch<web>, 0)\n"
            + "privileged { log(total) }\n"
        )


# --- confidence flows through recursion ------------------------------------

ID_CONF = (
    "type Token = A | B\n"
    "fn id(n, x) { if n == 0 { return x } else { return id(n - 1, x) } }\n"
)


def test_low_confidence_survives_recursion_and_is_blocked():
    # A low-confidence value threaded through recursion keeps its low floor
    # (confidence flows by min, part of the fixpoint), so it fails a higher
    # confidence requirement at the sink.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant publish confidence 80\n"
            + ID_CONF
            + "quarantined { let t = extract<Token>(fetch<web>) confidence 50 }\n"
            + "let r = id(2, t)\n"
            + "privileged { publish(r) }\n"
        )


def test_high_confidence_survives_recursion_and_passes():
    check_source(
        "grant publish confidence 80\n"
        + ID_CONF
        + "quarantined { let t = extract<Token>(fetch<web>) confidence 90 }\n"
        + "let r = id(2, t)\n"
        + "privileged { publish(r) }\n"
    )


# --- mutual recursion ------------------------------------------------------

def test_mutual_pure_recursion_is_cost_bounded():
    check_source(
        "grant log cost 1\n"
        "budget 5\n"
        'fn ping(x) { if x == "0" { return "done" } else { return pong(x) } }\n'
        'fn pong(x) { return ping("0") }\n'
        'let r = ping("1")\n'
        "privileged { log(r) }\n"
    )


def test_mutual_recursion_trusted_reaches_sink():
    check_source(
        "grant delete\n"
        'fn ping(x) { if x == "0" { return "done" } else { return pong(x) } }\n'
        'fn pong(x) { return ping("0") }\n'
        'let r = ping("1")\n'
        "privileged { delete(r) }\n"
    )


def test_sink_inside_recursion_rejects_tainted_result_at_fixpoint():
    # The sink consuming the recursive result lives INSIDE the function. On the
    # first (over-trusting) iteration the recursive result is assumed Trusted and
    # the sink would pass; the confirming iteration re-checks the body with the
    # converged (tainted) assumption and rejects it. This is the load-bearing
    # "errors surface at the fixpoint" guarantee.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "fn f(n) {\n"
            "  if n == 0 {\n"
            "    return fetch<web>\n"
            "  } else {\n"
            "    let r = f(n - 1)\n"
            "    privileged { delete(r) }\n"
            "    return r\n"
            "  }\n"
            "}\n"
            "let unused = f(3)\n"
        )


# --- cost fixpoint ---------------------------------------------------------

def test_pure_recursion_is_cost_bounded():
    # A pure (effect-free) recursive function adds zero cost regardless of depth,
    # so it is admissible under a budget. The cost fixpoint seeds at 0 and the
    # body cost stays 0 -> bounded.
    check_source(
        "grant log cost 1\n"
        "budget 5\n"
        "fn count(n) { if n == 0 { return 0 } else { return count(n - 1) } }\n"
        "let r = count(3)\n"
        "privileged { log(r) }\n"
    )


def test_effect_on_recursive_path_is_unbounded():
    # An effect that fires once per recursion level is genuinely unbounded:
    # the cost fixpoint diverges -> infinity -> rejected under any budget.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log cost 1\n"
            "budget 100\n"
            'fn spam(n) { if n == 0 { } else { log("x") spam(n - 1) } }\n'
            "privileged { spam(5) }\n"
        )


def test_effect_only_in_base_case_is_bounded():
    # A single-recursion effect that fires only at the base case happens once;
    # its finite cost must be admitted under a sufficient budget.
    check_source(
        "grant log cost 1\n"
        "budget 100\n"
        'fn descend(n) { if n == 0 { log("done") } else { descend(n - 1) } }\n'
        "privileged { descend(5) }\n"
    )


def test_mutual_recursion_propagates_taint():
    # pong injects tainted data; ping returns pong's result, so ping's result
    # must be tainted too — it cannot reach a sink.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            'fn ping(x) { if x == "0" { return "done" } else { return pong(x) } }\n'
            "fn pong(x) { return fetch<web> }\n"
            'let r = ping("1")\n'
            "privileged { delete(r) }\n"
        )
