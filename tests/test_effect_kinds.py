import pytest

from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError
from eidos.lexer import EidosSyntaxError


# --- parsing -------------------------------------------------------------

def test_parses_capability_kind_and_allow_policy():
    prog = parse("grant fetchUrl : net cost 2, print : console\nallow console, net\n")
    assert prog.kinds == {"fetchUrl": "net", "print": "console"}
    assert prog.costs == {"fetchUrl": 2}
    assert prog.allowed_kinds == frozenset({"console", "net"})


def test_kind_combines_with_all_modifiers_any_order():
    prog = parse("grant delete cost 4 : file irreversible confidence 90\n")
    assert prog.kinds == {"delete": "file"}
    assert prog.costs == {"delete": 4}
    assert prog.irreversible == frozenset({"delete"})
    assert prog.confidence_req == {"delete": 90}


def test_no_allow_policy_is_none():
    assert parse("grant log\n").allowed_kinds is None


def test_duplicate_allow_is_a_syntax_error():
    with pytest.raises(EidosSyntaxError):
        parse("allow net\nallow console\n")


# --- enforcement ---------------------------------------------------------

def test_no_policy_permits_any_kind():
    # backward compatibility: without `allow`, any effect kind is fine
    check_source(
        "grant fetchUrl : net\n"
        'privileged { fetchUrl("http://x") }\n'
    )


def test_policy_permits_matching_kind():
    check_source(
        "grant print : console\n"
        "allow console\n"
        'privileged { print("hi") }\n'
    )


def test_policy_rejects_disallowed_kind():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant fetchUrl : net\n"
            "allow console\n"
            'privileged { fetchUrl("http://x") }\n'
        )


def test_unkinded_effect_denied_under_a_policy_that_omits_effect():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant audit\n"           # default kind "effect"
            "allow console\n"
            'privileged { audit("x") }\n'
        )


def test_unkinded_effect_allowed_when_effect_kind_is_listed():
    check_source(
        "grant audit\n"
        "allow console, effect\n"
        'privileged { audit("x") }\n'
    )


# --- propagation through functions (context-sensitive) -------------------

def test_disallowed_effect_via_function_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant fetchUrl : net\n"
            "allow console\n"
            "fn grab(u) { fetchUrl(u) }\n"
            'privileged { grab("http://x") }\n'
        )


# --- composition with the four axes --------------------------------------

def test_kind_policy_composes_with_other_axes():
    check_source(
        "grant delete : file cost 3 irreversible confidence 80\n"
        "allow file\n"
        "budget 5\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<int>(page) confidence 90 }\n"
        "commit { delete(id) }\n"
    )


# --- runtime -------------------------------------------------------------

def test_policy_compliant_program_runs():
    calls = []
    r = run_source(
        "grant print : console\n"
        "allow console\n"
        'privileged { print("hi") }\n',
        capabilities={"print": lambda args: calls.append(args)},
    )
    assert len(r.trace) == 1 and calls == [["hi"]]
