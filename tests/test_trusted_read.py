"""Trusted-read: an ESCAPE-HATCH capability (`grant X trusted`) that reads
external data as TRUSTED — for self-hosting (read your own source). Gated by the
grant + allow policy so its use is visible and forbiddable."""
import pytest
from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_trusted_read_result_reaches_sink():
    # The escape hatch: trusted data may reach a sink and drive control flow.
    check_source(
        "grant loadSource trusted\ngrant log\n"
        'let src = loadSource("mycode.do")\n'
        "privileged { log(src) }\n"
    )


def test_trusted_read_can_branch():
    check_source(
        "grant loadSource trusted\n"
        'let src = loadSource("x")\n'
        'if src == "start" { }\n'
    )


def test_trusted_read_runs():
    r = run_source(
        'grant loadSource trusted\nlet src = loadSource("f")\n',
        capabilities={"loadSource": lambda a: "fn main(){}"},
    )
    assert r.env["src"] == "fn main(){}"


def test_trusted_read_still_gated_by_allow():
    # Auditability: `allow` can forbid the escape hatch (its kind isn't allowed).
    with pytest.raises(EidosTypeError):
        check_source(
            "allow console\ngrant loadSource trusted : disk\n"
            'let src = loadSource("x")\n'
            "privileged { }\n"
        )


def test_input_still_tainted_alongside_trusted():
    # Regression: plain `input` still returns tainted (can't reach a sink).
    with pytest.raises(EidosTypeError):
        check_source(
            "grant readFile input\ngrant log\n"
            'let d = readFile("x")\nprivileged { log(d) }\n'
        )
