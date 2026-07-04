"""Payload-carrying sum-type variants (Option/Result style), via per-variant
payload tracking. The TAG is always trusted (matching is safe); the PAYLOAD
carries its own trust (a tainted payload binding can't reach a sink)."""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_construct_and_match_binds_payload():
    r = run_source(
        "type Result = Ok(v) | Err(e)\n"
        "let x = Ok(42)\n"
        "let out = 0\n"
        "match x {\n"
        "  Ok(v) => { out = v }\n"
        "  Err(e) => { out = 0 - 1 }\n"
        "}\n"
    )
    assert r.env["out"] == 42


def test_match_picks_the_right_arm():
    r = run_source(
        "type Result = Ok(v) | Err(e)\n"
        "let x = Err(7)\n"
        "let out = 0\n"
        "match x { Ok(v) => { out = v } Err(e) => { out = e } }\n"
    )
    assert r.env["out"] == 7


def test_nullary_variants_still_work():
    r = run_source(
        "type Color = Red | Green | Blue\n"
        "let c = Green\n"
        "let out = 0\n"
        "match c { Red => { out = 1 } Green => { out = 2 } Blue => { out = 3 } }\n"
    )
    assert r.env["out"] == 2


def test_multi_payload_variant():
    r = run_source(
        "type Pair = P(a, b)\n"
        "let x = P(3, 4)\n"
        "let out = 0\n"
        "match x { P(a, b) => { out = a + b } }\n"
    )
    assert r.env["out"] == 7


# --- soundness -------------------------------------------------------------

def test_trusted_payload_reaches_sink():
    check_source(
        "type Box = B(v)\n"
        "grant log\n"
        "let x = B(42)\n"
        "match x { B(v) => { privileged { log(v) } } }\n"
    )


def test_tainted_payload_binding_cannot_reach_sink():
    with pytest.raises(EidosTypeError):
        check_source(
            "type Box = B(v)\n"
            "grant log\n"
            "let x = B(fetch<web>)\n"
            "match x { B(v) => { privileged { log(v) } } }\n"
        )


def test_match_on_tainted_payload_is_allowed_tag_is_trusted():
    # The tag is trusted, so matching is allowed; only the tainted payload is
    # blocked from a sink. The arm may still do trusted work.
    check_source(
        "type Box = B(v)\n"
        "grant log\n"
        "let x = B(fetch<web>)\n"
        "let safe = 0\n"
        "match x { B(v) => { safe = 1 } }\n"
        "privileged { log(safe) }\n"
    )


def test_variant_arity_is_checked():
    with pytest.raises(EidosTypeError):
        check_source("type P = Pair(a, b)\nlet x = Pair(1)\n")


def test_payload_variant_exhaustiveness():
    with pytest.raises(EidosTypeError):
        check_source(
            "type Result = Ok(v) | Err(e)\n"
            "let x = Ok(1)\n"
            "match x { Ok(v) => { } }\n"
        )


def test_extract_to_payload_enum_is_rejected():
    # extract stays nullary-only: a payload from a compromised extractor is
    # ill-defined, so reject it at the type level (rather than break at runtime).
    with pytest.raises(EidosTypeError):
        check_source(
            "type Result = Ok(v) | Err(e)\n"
            "quarantined { let r = extract<Result>(fetch<web>) }\n"
        )


def test_extract_to_nullary_enum_still_works():
    check_source(
        "type Cmd = Delete | Archive\n"
        "quarantined { let c = extract<Cmd>(fetch<web>) }\n"
    )


# --- recursive ADTs (the backbone of a self-hosted AST) ------------------

RECURSIVE_ADT = (
    "type Expr = Num(n) | Add(a, b)\n"
    "fn eval(e) {\n"
    "  match e {\n"
    "    Num(n) => { return n }\n"
    "    Add(a, b) => { return eval(a) + eval(b) }\n"
    "  }\n"
    "}\n"
    "let out = eval(Add(Num(1), Add(Num(2), Num(3))))\n"
)


def test_recursive_adt_typechecks():
    # A recursive enum traversed by a recursive match must type-check: checking
    # the non-matching arm binds its payloads to BOTTOM, so a recursive call on a
    # BOTTOM scrutinee must still bind that arm's payload variables.
    check_source(RECURSIVE_ADT)  # must not raise


def test_recursive_adt_evaluates():
    r = run_source(RECURSIVE_ADT)
    assert r.env["out"] == 6


RECURSIVE_ADT_MUL = (
    "type Expr = Num(n) | Add(a, b) | Mul(a, b)\n"
    "fn eval(e) {\n"
    "  match e {\n"
    "    Num(n) => { return n }\n"
    "    Add(a, b) => { return eval(a) + eval(b) }\n"
    "    Mul(a, b) => { return eval(a) * eval(b) }\n"
    "  }\n"
    "}\n"
    "let out = eval(Add(Num(1), Mul(Num(2), Add(Num(3), Num(4)))))\n"
)


def test_recursive_adt_strict_arith_typechecks():
    # A dead/unresolved arm binds its payloads to BOTTOM; a recursive call on
    # that BOTTOM must propagate BOTTOM (not normalize to UNIT), or a strict op
    # like `*` in that arm spuriously fails with "requires int operands".
    check_source(RECURSIVE_ADT_MUL)  # must not raise


def test_recursive_adt_strict_arith_evaluates():
    r = run_source(RECURSIVE_ADT_MUL)
    assert r.env["out"] == 1 + 2 * (3 + 4)  # == 15
