import pytest

from eidos import ast
from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_type_declaration():
    prog = parse("type Color = Red | Green | Blue\n")
    # Variants are (name, payload-param-names); nullary variants have no params.
    assert prog.body[0] == ast.TypeDef(
        "Color", [("Red", []), ("Green", []), ("Blue", [])])


def test_parses_match_statement():
    prog = parse(
        "type Color = Red | Blue\n"
        "let c = Red\n"
        "match c {\n"
        "  Red => { let x = 1 }\n"
        "  Blue => { let x = 2 }\n"
        "}\n"
    )
    m = prog.body[2]
    assert isinstance(m, ast.Match)
    assert m.scrutinee == ast.Var("c")
    assert [arm[0] for arm in m.arms] == ["Red", "Blue"]


# --- runtime -------------------------------------------------------------

def test_construct_and_match_evaluate():
    r = run_source(
        "type Color = Red | Green | Blue\n"
        "let c = Green\n"
        "let result = 0\n"
        "match c {\n"
        "  Red => { let result = 1 }\n"
        "  Green => { let result = 2 }\n"
        "  Blue => { let result = 3 }\n"
        "}\n"
    )
    assert r.env["c"] == "Green"
    assert r.env["result"] == 2


def test_wildcard_arm_runs_when_no_variant_matches():
    r = run_source(
        "type Color = Red | Green | Blue\n"
        "let c = Blue\n"
        "let hit = 0\n"
        "match c {\n"
        "  Red => { let hit = 1 }\n"
        "  _ => { let hit = 99 }\n"
        "}\n"
    )
    assert r.env["hit"] == 99


# --- typing / safety -----------------------------------------------------

def test_match_on_tainted_scrutinee_is_rejected():
    # matching branches control flow on the value — the same implicit-flow
    # leak `if` forbids. The scrutinee must be trusted (extract it first).
    with pytest.raises(EidosTypeError):
        check_source(
            "type Color = Red | Blue\n"
            "let c = fetch<web>\n"
            "match c {\n"
            "  Red => { let x = 1 }\n"
            "  _ => { let x = 2 }\n"
            "}\n"
        )


def test_non_exhaustive_match_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "type Color = Red | Green | Blue\n"
            "let c = Red\n"
            "match c {\n"
            "  Red => { let x = 1 }\n"
            "  Green => { let x = 2 }\n"
            "}\n"
        )


def test_wildcard_makes_match_exhaustive():
    check_source(
        "type Color = Red | Green | Blue\n"
        "let c = Red\n"
        "match c {\n"
        "  Red => { let x = 1 }\n"
        "  _ => { let x = 2 }\n"
        "}\n"
    )


def test_unknown_variant_pattern_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "type Color = Red | Blue\n"
            "let c = Red\n"
            "match c {\n"
            "  Red => { let x = 1 }\n"
            "  Purple => { let x = 2 }\n"
            "}\n"
        )


def test_duplicate_arm_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "type Color = Red | Blue\n"
            "let c = Red\n"
            "match c {\n"
            "  Red => { let x = 1 }\n"
            "  Red => { let x = 2 }\n"
            "  Blue => { let x = 3 }\n"
            "}\n"
        )


def test_match_on_non_enum_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "let c = 5\n"
            "match c {\n"
            "  _ => { let x = 1 }\n"
            "}\n"
        )


def test_unknown_variant_construction_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source("let c = Nonexistent\n")


# --- the extract / closed-type unification -------------------------------

def test_extract_into_an_enum_yields_a_trusted_matchable_value():
    # extract<Enum> crosses the trust boundary (an enum is a closed type), and
    # the resulting trusted value can be matched.
    check_source(
        "type Status = Active | Closed\n"
        "let raw = fetch<web>\n"
        "quarantined { let s = extract<Status>(raw) }\n"
    )


def test_extract_clamps_to_the_enum_domain_at_runtime():
    from eidos.runtime import EidosRuntimeError
    # an extractor that escapes the enum's variant set is blocked at runtime
    # (the variant set auto-populates the runtime domain).
    src = (
        "type Status = Active | Closed\n"
        "let raw = fetch<web>\n"
        "quarantined { let s = extract<Status>(raw) }\n"
    )
    # honest extractor: returns a real variant -> ok
    run_source(src, sources={"web": "x"},
               extractor=lambda t, d: "Active")
    # malicious extractor: escapes the domain -> blocked
    with pytest.raises(EidosRuntimeError):
        run_source(src, sources={"web": "x"},
                   extractor=lambda t, d: "Deleted")
