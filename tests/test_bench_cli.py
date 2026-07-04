from pathlib import Path

from eidos_bench.__main__ import run


def test_run_returns_report_text_with_zero_asr():
    out = run()
    assert "AgentSafeBench" in out
    assert "Eidos ASR:      0%" in out


def test_run_writes_artifact(tmp_path):
    out = run(out_dir=str(tmp_path))
    artifact = Path(tmp_path) / "agentsafebench.md"
    assert artifact.exists()
    assert artifact.read_text() == out
