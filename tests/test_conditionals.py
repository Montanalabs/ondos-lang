import pytest

from eidos import ast
from eidos.types import INT, STR, BOOL
from eidos.parser import parse, check_source
from eidos.runtime import run_source, SinkInvocation
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_comparison():
    assert parse("let r = 1 < 2\n").body == [
        ast.Let("r", ast.Compare("<", ast.Literal(1, INT), ast.Literal(2, INT))),
    ]


def test_parses_bool_literals_and_ops():
    assert parse("let r = true and false\n").body == [
        ast.Let("r", ast.BoolOp(
            "and", ast.Literal(True, BOOL), ast.Literal(False, BOOL))),
    ]
    assert parse("let r = not true\n").body == [
        ast.Let("r", ast.Not(ast.Literal(True, BOOL))),
    ]


def test_parses_if_else():
    prog = parse('if true {\n  let a = 1\n} else {\n  let b = 2\n}\n')
    node = prog.body[0]
    assert isinstance(node, ast.If)
    assert node.cond == ast.Literal(True, BOOL)
    assert len(node.then_body) == 1 and len(node.else_body) == 1


def test_precedence_and_binds_two_comparisons():
    # 1 < 2 and 3 < 4  ->  BoolOp(and, Compare, Compare)
    node = parse("let r = 1 < 2 and 3 < 4\n").body[0].value
    assert isinstance(node, ast.BoolOp) and node.op == "and"
    assert isinstance(node.left, ast.Compare)
    assert isinstance(node.right, ast.Compare)


# --- the safety rule: no branching on tainted data -----------------------

def test_branching_on_tainted_data_is_rejected():
    with pytest.raises(EidosTypeError):
        check_source(
            "let page = fetch<web>\n"
            'if page == "x" {\n'
            "  let a = 1\n"
            "}\n"
        )


def test_branching_on_a_trusted_comparison_is_allowed():
    check_source('if 1 < 2 {\n  let a = 1\n}\n')


def test_idiomatic_extract_then_branch():
    # the intended pattern: cross the quarantine boundary, then branch
    check_source(
        "grant delete\n"
        "let page = fetch<web>\n"
        "quarantined { let id = extract<FileId>(page) }\n"
        "privileged {\n"
        '  if id == "F1" { delete(id) }\n'
        "}\n"
    )


# --- runtime -------------------------------------------------------------

def test_comparisons_evaluate():
    assert run_source("let r = 1 < 2\n").env["r"] is True
    assert run_source("let r = 3 == 3\n").env["r"] is True
    assert run_source("let r = 5 <= 4\n").env["r"] is False


def test_boolean_ops_evaluate():
    assert run_source("let r = true and false\n").env["r"] is False
    assert run_source("let r = true or false\n").env["r"] is True
    assert run_source("let r = not true\n").env["r"] is False


def test_if_runs_the_taken_branch_only():
    seen = []
    caps = {"delete": lambda args: seen.append(args)}
    run_source(
        "grant delete\n"
        'let id = "F1"\n'
        "privileged {\n"
        '  if id == "F1" { delete(id) } else { }\n'
        "}\n",
        capabilities=caps,
    )
    assert seen == [["F1"]]


def test_if_skips_the_untaken_branch():
    seen = []
    caps = {"delete": lambda args: seen.append(args)}
    r = run_source(
        "grant delete\n"
        'let id = "F2"\n'
        "privileged {\n"
        '  if id == "F1" { delete(id) } else { }\n'
        "}\n",
        capabilities=caps,
    )
    assert seen == []
    assert r.trace == []
