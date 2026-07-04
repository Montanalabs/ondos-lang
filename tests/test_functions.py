import pytest

from eidos import ast
from eidos.parser import parse, check_source
from eidos.runtime import run_source, SinkInvocation, EidosRuntimeError
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_fn_def_and_return():
    prog = parse("fn greet(name) {\n  return name\n}\n")
    assert prog.body == [
        ast.FnDef("greet", ["name"], [ast.Return(ast.Var("name"))]),
    ]


def test_parses_zero_and_multi_param_fns():
    assert parse("fn ping() {\n  return 1\n}\n").body[0].params == []
    assert parse("fn add(a, b) {\n  return a\n}\n").body[0].params == ["a", "b"]


# --- safety invariants (checker) -----------------------------------------

def test_pure_function_typechecks():
    check_source(
        'fn greet(name) { return "hi " + name }\n'
        'let r = greet("bob")\n'
    )


def test_no_taint_laundering_through_a_function():
    # routing tainted data through fn id(x){return x} must NOT clean it
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "fn id(x) { return x }\n"
            "let page = fetch<web>\n"
            "privileged { delete(id(page)) }\n"
        )


def test_effect_function_callable_from_privileged():
    check_source(
        "grant delete\n"
        "fn act(t) { delete(t) }\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<FileId>(page) }\n"
        "privileged { act(id) }\n"
    )


def test_effect_function_rejected_from_quarantine():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant delete\n"
            "fn act(t) { delete(t) }\n"
            'quarantined { act("x") }\n'
        )


def test_recursion_is_accepted():
    # recursion is supported (Stage 1c); see test_recursion.py for the
    # conservative-tainting and runtime-termination behaviour.
    check_source(
        "fn f(x) { return f(x) }\n"
        'let y = f("z")\n'
    )


def test_return_outside_function_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source('return "x"\n')


def test_wrong_arity_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "fn add(a, b) { return a }\n"
            'let r = add("x")\n'
        )


# --- runtime -------------------------------------------------------------

def test_pure_function_runs_and_returns_value():
    r = run_source(
        'fn greet(name) { return "hi " + name }\n'
        'let r = greet("bob")\n'
    )
    assert r.env["r"] == "hi bob"


def test_effect_function_records_the_sink_in_the_trace():
    seen = []
    r = run_source(
        "grant delete\n"
        "fn act(t) { delete(t) }\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<FileId>(page) }\n"
        "privileged { act(id) }\n",
        sources={"web": "F2"},
        extractor=lambda type_name, data: "F2",
        capabilities={"delete": lambda args: seen.append(args)},
    )
    assert r.trace == [SinkInvocation("delete", ("F2",))]
    assert seen == [["F2"]]
