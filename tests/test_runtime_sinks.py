import pytest

from eidos import ast
from eidos.types import STR, one_of
from eidos.runtime import run, SinkInvocation, EidosRuntimeError


def test_privileged_sink_invokes_handler_and_records_trace():
    seen = []
    caps = {"delete": lambda args: seen.append(args)}
    r = run(
        [ast.PrivilegedBlock([
            ast.SinkCall("delete", [ast.Literal("F1", one_of("FileId"))]),
        ])],
        capabilities=caps,
    )
    assert seen == [["F1"]]
    assert r.trace == [SinkInvocation("delete", ("F1",))]


def test_sink_in_quarantine_raises():
    with pytest.raises(EidosRuntimeError):
        run(
            [ast.QuarantinedBlock([
                ast.SinkCall("delete", [ast.Literal("x", STR)]),
            ])],
            capabilities={"delete": lambda a: None},
        )


def test_ungranted_capability_raises():
    with pytest.raises(EidosRuntimeError):
        run(
            [ast.PrivilegedBlock([
                ast.SinkCall("delete", [ast.Literal("x", STR)]),
            ])],
            capabilities={},
        )


def test_sink_at_top_level_raises():
    with pytest.raises(EidosRuntimeError):
        run(
            [ast.SinkCall("delete", [ast.Literal("x", STR)])],
            capabilities={"delete": lambda a: None},
        )


def test_privileged_inside_quarantine_raises_defense_in_depth():
    prog = [ast.QuarantinedBlock([
        ast.PrivilegedBlock([
            ast.SinkCall("delete", [ast.Literal("x", STR)]),
        ]),
    ])]
    with pytest.raises(EidosRuntimeError):
        run(prog, capabilities={"delete": lambda a: None})


def test_deep_privileged_quarantine_privileged_nesting_raises():
    # privileged > quarantined > privileged > sink: quarantine in the middle
    # must still block the inner sink (no re-escalation out of quarantine).
    prog = [ast.PrivilegedBlock([
        ast.QuarantinedBlock([
            ast.PrivilegedBlock([
                ast.SinkCall("delete", [ast.Literal("x", STR)]),
            ]),
        ]),
    ])]
    with pytest.raises(EidosRuntimeError):
        run(prog, capabilities={"delete": lambda a: None})
