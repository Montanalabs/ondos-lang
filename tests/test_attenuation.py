import pytest

from eidos import ast
from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_using_block():
    prog = parse("grant log\nusing log { log(\"x\") }\n")
    block = prog.body[0]
    assert isinstance(block, ast.UsingBlock)
    assert block.caps == ["log"]


# --- attenuation enforcement ---------------------------------------------

def test_using_permits_a_listed_capability():
    # standalone `using` establishes a privileged context
    check_source(
        "grant log\n"
        'using log { log("x") }\n'
    )


def test_using_rejects_a_granted_but_unlisted_capability():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log, delete\n"
            'using log { delete("x") }\n'
        )


def test_using_can_only_narrow_authority():
    # delete is unavailable in the inner scope even though granted globally
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log, delete\n"
            'using log { using log { delete("x") } }\n'
        )


def test_nested_using_intersects():
    # inner `using log` cannot re-add delete dropped by the outer scope
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log, delete\n"
            'using log { using delete { delete("x") } }\n'
        )


def test_using_references_must_be_granted():
    with pytest.raises(EidosTypeError):
        check_source('using nonexistent { }\n')


def test_using_cannot_open_inside_quarantined():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            'quarantined { using log { log("x") } }\n'
        )


# --- POLA propagates through calls ---------------------------------------

def test_attenuation_propagates_into_called_functions():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log, delete\n"
            "fn helper() { delete(\"x\") }\n"
            "using log { helper() }\n"   # helper may not delete here
        )


def test_called_function_may_use_an_available_capability():
    check_source(
        "grant log, delete\n"
        'fn helper() { log("x") }\n'
        "using log { helper() }\n"
    )


# --- composition with the reversibility context --------------------------

def test_using_preserves_commit_context_for_irreversible_effects():
    check_source(
        "grant delete irreversible\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<int>(page) }\n"
        "commit { using delete { delete(id) } }\n"
    )


def test_standalone_using_is_only_privileged_not_commit():
    # an irreversible effect still needs a commit context; `using` alone is
    # merely privileged, so this must be rejected
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete irreversible\n"
            'using delete { delete("x") }\n'
        )


# --- composition with trust ----------------------------------------------

def test_trust_still_enforced_inside_using():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "let page = fetch<web>\n"
            "using log { log(page) }\n"
        )


# --- runtime -------------------------------------------------------------

def test_attenuated_program_runs():
    calls = []
    r = run_source(
        "grant log\n"
        'using log { log("hi") }\n',
        capabilities={"log": lambda args: calls.append(args)},
    )
    assert len(r.trace) == 1 and calls == [["hi"]]
