"""Lvalue assignment: `xs[i] = v`, `m[k] = v`, `r.f = v`. Value semantics via
copy-on-write at the mutation site, so a mutation never leaks through an alias
(keeping the checker's per-variable trust tracking sound)."""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_index_assignment_updates_element():
    assert run_source("let xs = [1, 2, 3]\nxs[1] = 9\n").env["xs"] == [1, 9, 3]


def test_field_assignment_updates_field():
    assert run_source("let r = {a: 1, b: 2}\nr.a = 9\n").env["r"] == {
        "a": 9, "b": 2}


def test_map_key_assignment():
    assert run_source('let m = map{"a": 1}\nm["b"] = 2\n').env["m"] == {
        "a": 1, "b": 2}


def test_assignment_is_value_semantics_not_aliasing():
    # Copy-on-write: mutating xs must not affect an earlier binding of it.
    r = run_source("let xs = [1, 2, 3]\nlet ys = xs\nxs[0] = 9\n")
    assert r.env["xs"] == [9, 2, 3]
    assert r.env["ys"] == [1, 2, 3]


# --- soundness -------------------------------------------------------------

def test_tainted_element_taints_the_list():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "let xs = [1, 2, 3]\n"
            "xs[0] = fetch<web>\n"
            "privileged { log(xs) }\n"
        )


def test_tainted_field_is_tracked_per_field():
    # r.secret becomes tainted; r.name stays trusted and still reaches a sink.
    check_source(
        "grant log\n"
        'let r = {name: "ok", secret: 0}\n'
        "r.secret = fetch<web>\n"
        "privileged { log(r.name) }\n"
    )


def test_tainted_field_blocks_that_field_at_a_sink():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            'let r = {name: "ok", secret: 0}\n'
            "r.secret = fetch<web>\n"
            "privileged { log(r.secret) }\n"
        )


def test_assign_index_of_non_container_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source("let x = 5\nx[0] = 1\n")
