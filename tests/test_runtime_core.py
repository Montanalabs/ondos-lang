import pytest

from eidos import ast
from eidos.types import STR, INT
from eidos.runtime import run, ExecutionResult, EidosRuntimeError


def test_runs_lets_and_binds_env():
    r = run([
        ast.Let("x", ast.Literal("hi", STR)),
        ast.Let("n", ast.Literal(5, INT)),
    ])
    assert isinstance(r, ExecutionResult)
    assert r.env["x"] == "hi"
    assert r.env["n"] == 5
    assert r.trace == []


def test_taint_source_reads_from_sources():
    r = run([ast.Let("p", ast.TaintSource("web", STR))],
            sources={"web": "DATA"})
    assert r.env["p"] == "DATA"


def test_combine_concatenates_as_strings():
    r = run([
        ast.Let("g", ast.Combine(ast.Literal("a", STR), ast.Literal("b", STR), STR)),
    ])
    assert r.env["g"] == "ab"


def test_undefined_var_raises_runtime_error():
    with pytest.raises(EidosRuntimeError):
        run([ast.Var("missing")])


def test_missing_source_raises_runtime_error():
    with pytest.raises(EidosRuntimeError):
        run([ast.Let("p", ast.TaintSource("web", STR))])  # no sources provided
