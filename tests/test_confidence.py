import pytest

from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_grant_confidence_requirement():
    prog = parse("grant publish confidence 80\n")
    assert prog.confidence_req == {"publish": 80}


def test_parses_extract_confidence_floor():
    prog = parse("quarantined { let x = extract<int>(fetch<web>) confidence 50 }\n")
    extract = prog.body[0].body[0].value
    assert extract.confidence == 50


def test_modifiers_combine_with_cost_and_irreversibility():
    prog = parse("grant delete cost 4 irreversible confidence 95\n")
    assert prog.costs == {"delete": 4}
    assert prog.irreversible == frozenset({"delete"})
    assert prog.confidence_req == {"delete": 95}


# --- the confidence contract ---------------------------------------------

def _prog(extract_clause, grant_clause, arg="id"):
    return (
        f"grant publish {grant_clause}\n"
        "let page = fetch<web>\n"
        f"quarantined {{ let id = extract<int>(page){extract_clause} }}\n"
        f"privileged {{ publish({arg}) }}\n"
    )


def test_sufficient_confidence_reaches_the_effect():
    check_source(_prog(" confidence 90", "confidence 80"))   # 90 >= 80


def test_insufficient_confidence_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(_prog(" confidence 50", "confidence 80"))  # 50 < 80


def test_plain_extract_is_fully_confident_by_default():
    check_source(_prog("", "confidence 80"))   # default floor 100 >= 80


def test_effect_without_a_requirement_accepts_low_confidence():
    # backward compatibility: no confidence requirement => no check
    check_source(_prog(" confidence 10", ""))


# --- confidence cannot be laundered (flows by min) -----------------------

def test_confidence_flows_through_arithmetic():
    # a low-confidence int plus a literal stays low-confidence
    with pytest.raises(EidosTypeError):
        check_source(
            "grant publish confidence 80\n"
            "let page = fetch<web>\n"
            "quarantined { let id = extract<int>(page) confidence 50 }\n"
            "privileged { publish(id + 1) }\n"
        )


def test_min_of_two_confidences_wins():
    # combining a 90 value with a 50 value yields 50 -> rejected by 80
    with pytest.raises(EidosTypeError):
        check_source(
            "grant publish confidence 80\n"
            "let page = fetch<web>\n"
            "quarantined {\n"
            "  let hi = extract<int>(page) confidence 90\n"
            "  let lo = extract<int>(page) confidence 50\n"
            "}\n"
            "privileged { publish(hi + lo) }\n"
        )


def test_high_confidence_arithmetic_still_passes():
    check_source(
        "grant publish confidence 80\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<int>(page) confidence 95 }\n"
        "privileged { publish(id + 1) }\n"   # min(95, 100) = 95 >= 80
    )


# --- composition with the other axes -------------------------------------

def test_confidence_composes_with_cost_and_reversibility():
    check_source(
        "grant publish cost 2 irreversible confidence 80\n"
        "budget 5\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<int>(page) confidence 90 }\n"
        "commit { publish(id) }\n"
    )


# --- runtime (confidence is static-only this increment) ------------------

def test_confidence_annotated_program_runs():
    calls = []
    r = run_source(
        "grant publish confidence 80\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<int>(page) confidence 90 }\n"
        "privileged { publish(id) }\n",
        sources={"web": "5"},
        extractor=lambda t, d: 5,
        capabilities={"publish": lambda args: calls.append(args)},
    )
    assert len(r.trace) == 1 and calls == [[5]]
