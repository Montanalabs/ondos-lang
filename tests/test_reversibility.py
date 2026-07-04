import pytest

from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_irreversible_marker():
    prog = parse("grant delete irreversible, log\n")
    assert prog.irreversible == frozenset({"delete"})


def test_modifiers_combine_in_any_order():
    a = parse("grant send cost 4 irreversible\n")
    assert a.costs == {"send": 4} and a.irreversible == frozenset({"send"})
    b = parse("grant send irreversible cost 4\n")
    assert b.costs == {"send": 4} and b.irreversible == frozenset({"send"})


def test_unmarked_and_explicit_reversible_are_not_irreversible():
    prog = parse("grant cache, log reversible\n")
    assert prog.irreversible == frozenset()


# --- the commit scope ----------------------------------------------------

_PROLOGUE = (
    "grant delete irreversible\n"
    "let page = fetch<web>\n"
    "quarantined { let id = extract<int>(page) }\n"
)


def test_irreversible_effect_in_privileged_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(_PROLOGUE + "privileged { delete(id) }\n")


def test_irreversible_effect_in_commit_is_allowed():
    check_source(_PROLOGUE + "commit { delete(id) }\n")


def test_reversible_effect_in_commit_is_allowed():
    check_source(
        "grant log\n"
        'commit { log("ok") }\n'
    )


def test_reversible_effect_in_privileged_still_works():
    # backward compatibility: unmarked effects need no commit scope
    check_source(
        "grant log\n"
        'privileged { log("ok") }\n'
    )


# --- the trust invariant is unchanged inside commit ----------------------

def test_tainted_arg_cannot_reach_an_irreversible_effect():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete irreversible\n"
            "let page = fetch<web>\n"
            "commit { delete(page) }\n"
        )


def test_commit_cannot_introduce_tainted_data():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete irreversible\n"
            "commit { let x = fetch<web> }\n"
        )


def test_commit_cannot_open_inside_quarantined():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete irreversible\n"
            "quarantined { commit { delete(\"x\") } }\n"
        )


# --- capabilities propagate through calls (context-sensitive) ------------

def test_irreversible_effect_via_function_is_gated_by_caller_context():
    fn = (
        "grant delete irreversible\n"
        "fn purge(x) { delete(x) }\n"
    )
    # called in commit -> body checked in COMMIT -> allowed
    check_source(fn + 'commit { purge("id") }\n')
    # called in privileged -> body checked in PRIVILEGED -> rejected
    with pytest.raises(EidosTypeError):
        check_source(fn + 'privileged { purge("id") }\n')


# --- runtime -------------------------------------------------------------

def test_commit_program_runs_and_records_the_irreversible_effect():
    calls = []
    r = run_source(
        "grant delete irreversible\n"
        'commit { delete("id-7") }\n',
        capabilities={"delete": lambda args: calls.append(args)},
    )
    assert len(r.trace) == 1
    assert calls == [["id-7"]]


def test_reversibility_composes_with_cost_budget():
    # an irreversible, costed effect inside commit, within budget
    check_source(
        "grant delete cost 3 irreversible\n"
        "budget 5\n"
        'commit { delete("id") }\n'
    )
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete cost 3 irreversible\n"
            "budget 5\n"
            'commit { delete("a") delete("b") }\n'   # 6 > 5
        )
