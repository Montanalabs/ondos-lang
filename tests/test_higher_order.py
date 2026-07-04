"""First-class function values + indirect calls (higher-order functions).

See docs/superpowers/specs/2026-06-30-eidos-first-class-functions-design.md.
"""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_indirect_call_typechecks_and_reaches_sink():
    # A named function passed as a value and called indirectly produces a
    # trusted result that may reach a sink.
    check_source(
        "grant log\n"
        "fn inc(x) { return x + 1 }\n"
        "fn apply(f, v) { return f(v) }\n"
        "let r = apply(inc, 41)\n"
        "privileged { log(r) }\n"
    )


def test_indirect_call_under_budget_is_conservatively_rejected():
    # The cost analyzer cannot statically resolve an indirect call's target, so
    # under a budget it must treat the call as unbounded rather than undercount
    # (which would let an over-budget effect pass static analysis and only fail
    # at runtime, breaking the static-pass => runtime-safe guarantee).
    with pytest.raises(EidosTypeError):
        check_source(
            "grant expensive cost 10\n"
            "budget 5\n"
            "fn doit() { expensive() }\n"
            "fn apply(f) { f() }\n"
            "privileged { apply(doit) }\n"
        )


def test_cost_not_undercounted_when_param_shadows_function_name():
    # A parameter named `f` shadows the top-level `fn f`. The checker resolves
    # the call `f(x)` env-first (indirect), but the cost pass must NOT resolve it
    # to the unrelated top-level `fn f` (which is cheap) — that would undercount
    # and let an over-budget effectful call pass static analysis.
    with pytest.raises(EidosTypeError):
        check_source(
            "budget 1\n"
            "grant emit cost 1\n"
            "fn f(x) { return x }\n"
            "fn real(x) { privileged { emit(x) } }\n"
            "fn run(f, x) { f(x) f(x) f(x) }\n"
            'run(real, "hi")\n'
        )


def test_cost_not_undercounted_when_let_shadows_function_name():
    # Same hole via a `let` binding that shadows a top-level function name.
    with pytest.raises(EidosTypeError):
        check_source(
            "budget 2\n"
            "grant big cost 4\n"
            "fn f(x) { return x }\n"
            "fn big_fn(x) { privileged { big(x) } }\n"
            "let f = big_fn\n"
            'f("hi")\n'
        )


def test_indirect_call_computes_correct_value():
    r = run_source(
        "fn inc(x) { return x + 1 }\n"
        "fn apply(f, v) { return f(v) }\n"
        "let r = apply(inc, 41)\n"
    )
    assert r.env["r"] == 42


# --- capstone: higher-order recursion (map-and-sum) -------------------------

MAPSUM = (
    "fn mapsum(f, xs, i) {\n"
    "  if i == len(xs) {\n"
    "    return 0\n"
    "  } else {\n"
    "    return f(xs[i]) + mapsum(f, xs, i + 1)\n"
    "  }\n"
    "}\n"
)


def test_higher_order_recursion_typechecks_and_reaches_sink():
    # f is threaded through the recursion; the fixpoint key includes the
    # function value's targets, so it converges trusted over a trusted list.
    check_source(
        "grant log\n"
        "fn inc(x) { return x + 1 }\n"
        + MAPSUM
        + "let total = mapsum(inc, [10, 20, 30], 0)\n"
        + "privileged { log(total) }\n"
    )


def test_higher_order_recursion_computes_correct_value():
    r = run_source(
        "fn inc(x) { return x + 1 }\n"
        + MAPSUM
        + "let total = mapsum(inc, [10, 20, 30], 0)\n"
    )
    # map inc over [10,20,30] -> [11,21,31], sum = 63
    assert r.env["total"] == 63


# --- soundness -------------------------------------------------------------

def test_higher_order_applied_to_tainting_function_is_blocked():
    # A function that taints its result, applied via a higher-order function,
    # yields a tainted result that cannot reach a sink.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "fn taint(x) { return fetch<web> }\n"
            "fn apply(f, v) { return f(v) }\n"
            "let r = apply(taint, 1)\n"
            "privileged { log(r) }\n"
        )


def test_attenuation_propagates_through_indirect_call():
    # `using log` attenuates authority to {log}; an effectful function called
    # indirectly inside it cannot perform an effect outside that set.
    prog = (
        "grant log\n"
        "grant sendEmail\n"
        "fn mailer() { sendEmail() }\n"
        "fn run(f) { f() }\n"
    )
    # Attenuated: sendEmail is not available -> rejected even via indirection.
    with pytest.raises(EidosTypeError):
        check_source(prog + "using log { run(mailer) }\n")
    # Unattenuated control: the same indirection is fine with full authority.
    check_source(prog + "privileged { run(mailer) }\n")


def test_function_value_cannot_be_stored_in_container():
    with pytest.raises(EidosTypeError):
        check_source(
            "fn a() { return 1 }\n"
            "let fns = [a]\n"
        )


def test_calling_a_non_function_value_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "fn apply(f) { return f(1) }\n"
            "let r = apply(5)\n"
        )


def test_returned_function_union_dispatches():
    # pick returns one of two functions (a static union); calling the result
    # checks both targets. Both are trusted, so the result reaches the sink.
    check_source(
        "grant log\n"
        "fn fa() { return 1 }\n"
        "fn fb() { return 2 }\n"
        "fn pick(b) { if b == 0 { return fa } else { return fb } }\n"
        "let g = pick(1)\n"
        "let r = g()\n"
        "privileged { log(r) }\n"
    )
    r = run_source(
        "fn fa() { return 1 }\n"
        "fn fb() { return 2 }\n"
        "fn pick(b) { if b == 0 { return fa } else { return fb } }\n"
        "let g = pick(1)\n"
        "let r = g()\n"
    )
    assert r.env["r"] == 2  # runtime is concrete: pick(1) -> fb -> 2


# --- the whole consequence system propagates through indirect calls ---------

def test_effect_kind_policy_propagates_through_indirect_call():
    prog = ("grant fetchUrl : net\n"
            "fn doit() { privileged { fetchUrl() } }\n"
            "fn run(f) { f() }\n")
    # `allow console` forbids the net effect even when reached indirectly.
    with pytest.raises(EidosTypeError):
        check_source("allow console\n" + prog + "privileged { run(doit) }\n")
    # `allow net` permits it.
    check_source("allow net\n" + prog + "privileged { run(doit) }\n")


def test_reversibility_propagates_through_indirect_call():
    prog = ("grant del irreversible\n"
            "fn doit() { del() }\n"
            "fn run(f) { f() }\n")
    # An irreversible effect reached indirectly still needs a commit block.
    with pytest.raises(EidosTypeError):
        check_source(prog + "privileged { run(doit) }\n")
    check_source(prog + "commit { run(doit) }\n")


def test_confidence_requirement_propagates_through_indirect_call():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant pub confidence 80\n"
            "type T = A | B\n"
            "fn doit(v) { privileged { pub(v) } }\n"
            "fn run(f, v) { f(v) }\n"
            "quarantined { let t = extract<T>(fetch<web>) confidence 50 }\n"
            "privileged { run(doit, t) }\n"
        )


def test_returned_function_union_taints_if_any_target_taints():
    # If any target in the union taints its result, calling the union value is
    # tainted -> cannot reach a sink (the union join is sound).
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "fn fa() { return 1 }\n"
            "fn fb() { return fetch<web> }\n"
            "fn pick(b) { if b == 0 { return fa } else { return fb } }\n"
            "let g = pick(1)\n"
            "let r = g()\n"
            "privileged { log(r) }\n"
        )


def test_function_value_has_clean_repr_and_equality():
    from eidos.runtime import _FunctionValue
    assert repr(_FunctionValue("greet")) == "<fn greet>"
    assert _FunctionValue("f") == _FunctionValue("f")
    assert _FunctionValue("f") != _FunctionValue("g")
