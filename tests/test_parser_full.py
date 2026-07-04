from eidos import ast
from eidos.types import STR, one_of
from eidos.parser import parse


SAFE = """
let page = fetch<web>
quarantined {
  let id = extract<FileId>(page)
}
privileged {
  delete(id)
}
"""


def test_parses_the_safe_program_to_expected_ast():
    prog = parse(SAFE)
    assert prog.body == [
        ast.Let("page", ast.TaintSource("web", STR)),
        ast.QuarantinedBlock([
            ast.Let("id", ast.Extract(one_of("FileId"), ast.Var("page"))),
        ]),
        ast.PrivilegedBlock([
            ast.SinkCall("delete", [ast.Var("id")]),
        ]),
    ]


def test_call_with_multiple_args():
    prog = parse('pay(amount, "memo")')
    assert prog.body == [
        ast.SinkCall("pay", [ast.Var("amount"), ast.Literal("memo", STR)]),
    ]


def test_call_with_no_args():
    prog = parse("ping()")
    assert prog.body == [ast.SinkCall("ping", [])]


def test_combine_is_left_associative():
    prog = parse('a + b + c')
    assert prog.body == [
        ast.Combine(
            ast.Combine(ast.Var("a"), ast.Var("b"), STR),
            ast.Var("c"),
            STR,
        ),
    ]


def test_combine_inside_call():
    prog = parse('send(prefix + page)')
    assert prog.body == [
        ast.SinkCall("send", [
            ast.Combine(ast.Var("prefix"), ast.Var("page"), STR),
        ]),
    ]
