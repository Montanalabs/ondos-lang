"""Type errors carry a source position pointing at the offending construct."""
import pytest

from eidos.parser import check_source
from eidos.errors import EidosTypeError


def _pos(src):
    try:
        check_source(src)
    except EidosTypeError as e:
        return (e.line, e.col)
    raise AssertionError("expected a type error")


def test_branch_on_tainted_points_at_the_if():
    # The `if` is on line 3.
    line, col = _pos('grant log\nlet d = fetch<web>\nif d == "x" { privileged { log("y") } }\n')
    assert line == 3


def test_tainted_sink_arg_points_at_the_call_line():
    line, col = _pos("grant log\nlet d = fetch<web>\nprivileged {\n  log(d)\n}\n")
    assert line == 4


def test_position_is_rendered_in_the_message():
    try:
        check_source("grant log\nlet d = fetch<web>\nprivileged { log(d) }\n")
    except EidosTypeError as e:
        assert "line 3" in str(e)


def test_clean_program_has_no_error():
    check_source("grant log\nprivileged { log(1) }\n")


def test_cli_renders_caret_diagnostic():
    from eidos.cli import _render_diagnostic
    from eidos.errors import EidosTypeError
    src = "grant send\nlet page = fetch<web>\nprivileged {\n  send(page)\n}\n"
    e = EidosTypeError("tainted", line=4, col=8)
    out = _render_diagnostic("x.do", src, e)
    assert "x.do:4:8: tainted" in out
    assert "send(page)" in out
    # the caret column aligns under `page`
    caret_line = out.splitlines()[-1]
    assert caret_line.strip() == "^"
    assert caret_line.index("^") == out.splitlines()[1].index("page")
