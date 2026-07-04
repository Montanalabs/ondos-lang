"""Input capabilities (`grant readFile input`): a capability that returns TAINTED
external data (a file/API read) — the flagship threat model, capability-gated."""
import pytest
from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_input_result_is_tainted_and_blocked_at_sink():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant readFile input\ngrant log\n"
            'let d = readFile("x")\n'
            "privileged { log(d) }\n"
        )


def test_flagship_read_extract_act():
    # Read untrusted input -> extract to a closed type -> act. The safe pattern.
    check_source(
        "grant readFile input\ngrant delete\n"
        "type FileId = A | B\n"
        'let d = readFile("listing")\n'
        "quarantined { let id = extract<FileId>(d) }\n"
        "privileged { delete(id) }\n"
    )


def test_input_cannot_run_in_privileged():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant readFile input\n"
            'privileged { let d = readFile("x") }\n'
        )


def test_input_data_cannot_drive_control_flow():
    with pytest.raises(EidosTypeError):
        check_source('grant readFile input\nif readFile("x") == "y" { }\n')


def test_input_gated_by_allow_policy():
    with pytest.raises(EidosTypeError):
        check_source('allow net\ngrant readFile input : disk\nlet d = readFile("x")\n')


def test_input_runs_and_returns_data():
    r = run_source(
        'grant readFile input\nlet d = readFile("greeting")\n',
        capabilities={"readFile": lambda a: "hi " + a[0]},
    )
    assert r.env["d"] == "hi greeting"
