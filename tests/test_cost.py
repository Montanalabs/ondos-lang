import pytest

from eidos.parser import parse, check_source
from eidos.runtime import run_source, EidosRuntimeError
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_grant_costs_and_budget():
    prog = parse("grant delete cost 5, log cost 1, audit\nbudget 10\n")
    assert prog.costs == {"delete": 5, "log": 1}  # audit defaults (not listed)
    assert "audit" in prog.sinks
    assert prog.budget == 10


def test_budget_absent_is_none():
    assert parse("grant log\n").budget is None


# --- backward compatibility ----------------------------------------------

def test_no_budget_means_cost_is_not_enforced():
    # a costly effect with no declared budget type-checks (cost representational)
    check_source(
        "grant delete cost 999\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<int>(page) }\n"
        "privileged { delete(id) }\n"
    )


# --- static enforcement: within / over budget ----------------------------

def _effect_prog(cost_decl, budget, n_calls):
    body = " ".join(['log("x")'] * n_calls)
    return (
        f"grant log {cost_decl}\n"
        f"budget {budget}\n"
        f"privileged {{ {body} }}\n"
    )


def test_program_within_budget_checks():
    check_source(_effect_prog("cost 2", 6, 3))  # 2*3 = 6 <= 6


def test_program_over_budget_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(_effect_prog("cost 2", 5, 3))  # 2*3 = 6 > 5


def test_default_cost_is_one():
    check_source(_effect_prog("", 1, 1))           # default 1 <= 1
    with pytest.raises(EidosTypeError):
        check_source(_effect_prog("", 0, 1))       # default 1 > 0


# --- control flow: max over branches, not sum ----------------------------

def test_if_uses_max_over_branches():
    # both branches cost 6; budget 7. max(6,6)=6 passes; a sum (12) would fail.
    check_source(
        "grant a cost 6, b cost 6\n"
        "budget 7\n"
        "privileged { if true { a(\"x\") } else { b(\"y\") } }\n"
    )


def test_match_uses_max_over_arms():
    check_source(
        "type T = X | Y\n"
        "grant a cost 6, b cost 6\n"
        "budget 7\n"
        "let t = X\n"
        "privileged { match t { X => { a(\"p\") } Y => { b(\"q\") } } }\n"
    )


# --- function-call cost --------------------------------------------------

def test_function_body_cost_is_counted_at_each_call():
    src = (
        "grant log cost 3\n"
        "budget {budget}\n"
        "fn noisy() {{ log(\"x\") }}\n"
        "privileged {{ noisy() noisy() }}\n"   # 3 + 3 = 6
    )
    check_source(src.format(budget=6))
    with pytest.raises(EidosTypeError):
        check_source(src.format(budget=5))


def test_effectful_recursion_under_a_budget_is_rejected():
    # a recursive effect cannot be cost-bounded (unbounded call count) -> inf.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log cost 1\n"
            "budget 100\n"
            "fn spam(n) { log(\"x\") spam(n) }\n"
            "privileged { spam(1) }\n"
        )


# --- runtime (defense-in-depth) ------------------------------------------

def test_budgeted_program_runs_and_records_effects():
    log_calls = []
    r = run_source(
        "grant log cost 2\n"
        "budget 5\n"
        'privileged { log("hi") log("there") }\n',   # 4 <= 5
        capabilities={"log": lambda args: log_calls.append(args)},
    )
    assert len(r.trace) == 2
    assert len(log_calls) == 2
