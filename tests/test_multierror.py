"""Multi-error reporting: check_source_all returns all top-level errors."""
from eidos.parser import check_source_all


def test_reports_multiple_independent_errors():
    src = (
        "grant log\n"
        "let a = fetch<web>\n"
        "let b = fetch<inbox>\n"
        "privileged { log(a) }\n"   # error 1: tainted a
        "privileged { log(b) }\n"   # error 2: tainted b
    )
    errors = check_source_all(src)
    assert len(errors) == 2
    assert all(e.line for e in errors)


def test_clean_program_has_no_errors():
    assert check_source_all("grant log\nprivileged { log(1) }\n") == []


def test_syntax_error_is_single():
    errors = check_source_all("let x = \n")
    assert len(errors) == 1
