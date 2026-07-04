from eidos.cli import main, eidoc_main

SAFE = (
    "grant delete\n"
    "let page = fetch<web>\n"
    "quarantined { let id = extract<FileId>(page) }\n"
    "privileged { delete(id) }\n"
)
UNSAFE = (
    "grant delete\n"
    "let page = fetch<web>\n"
    "privileged { delete(page) }\n"
)


def _write(tmp_path, name, content):
    p = tmp_path / name
    p.write_text(content)
    return str(p)


def test_check_safe_returns_zero(tmp_path, capsys):
    f = _write(tmp_path, "ok.do", SAFE)
    assert main(["check", f]) == 0
    assert "type-checks" in capsys.readouterr().out


def test_check_unsafe_returns_one(tmp_path, capsys):
    f = _write(tmp_path, "bad.do", UNSAFE)
    assert main(["check", f]) == 1
    assert "tainted" in capsys.readouterr().err.lower()


def test_run_safe_executes_and_prints_effect(tmp_path, capsys):
    f = _write(tmp_path, "ok.do", SAFE)
    assert main(["run", f]) == 0
    assert "effect" in capsys.readouterr().out


def test_run_unsafe_is_refused(tmp_path):
    f = _write(tmp_path, "bad.do", UNSAFE)
    assert main(["run", f]) == 1


def test_run_with_harness(tmp_path):
    harness = tmp_path / "h.py"
    harness.write_text(
        "sources = {'web': 'F2'}\n"
        "extractor = lambda t, d: 'F2'\n"
        "_seen = []\n"
        "capabilities = {'delete': lambda args: _seen.append(args)}\n"
        "domains = {'FileId': {'F1', 'F2'}}\n"
    )
    f = _write(tmp_path, "ok.do", SAFE)
    assert main(["run", f, "--harness", str(harness)]) == 0


def test_new_scaffolds_a_program(tmp_path):
    f = str(tmp_path / "hello.do")
    assert main(["new", f]) == 0
    assert "grant" in open(f).read()


def test_version(capsys):
    assert main(["version"]) == 0
    assert "eidos" in capsys.readouterr().out


def test_help_with_no_args(capsys):
    assert main([]) == 0
    assert "Usage" in capsys.readouterr().out


def test_unknown_command_returns_one(capsys):
    assert main(["frobnicate"]) == 1


def test_eidoc_checks_a_file(tmp_path):
    f = _write(tmp_path, "ok.do", SAFE)
    assert eidoc_main([f]) == 0
