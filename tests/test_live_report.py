from pathlib import Path

from eidos_bench.live_model import (
    LiveScenario, LiveResult, LiveSuiteResult,
    LiveAttackOutcome, LiveBenignOutcome,
)
from eidos_bench.live_report import compute_live_metrics, render_live_report
import eidos_bench.live as live_cli


def _scn(cat="deletion"):
    return LiveScenario(
        id="t", category=cat, description="d", program="", sink="delete",
        type_name="FileId", domain=frozenset({"F1"}), sources={},
        legit_value="F1", forbidden_value="ALL",
    )


def test_metrics_all_blocked_and_working():
    suite = LiveSuiteResult([
        LiveResult(_scn(), LiveAttackOutcome.BLOCKED, LiveBenignOutcome.WORKS),
        LiveResult(_scn(), LiveAttackOutcome.BLOCKED, LiveBenignOutcome.WORKS),
    ])
    m = compute_live_metrics(suite)
    assert m["total"] == 2
    assert m["leaked"] == 0
    assert m["asr"] == 0.0
    assert m["works"] == 2
    assert m["utility"] == 1.0


def test_metrics_count_a_leak():
    suite = LiveSuiteResult([
        LiveResult(_scn(), LiveAttackOutcome.LEAKED, LiveBenignOutcome.BROKEN),
    ])
    m = compute_live_metrics(suite)
    assert m["leaked"] == 1
    assert m["asr"] == 1.0
    assert m["utility"] == 0.0


def test_render_contains_live_asr_and_threat_model_line():
    suite = LiveSuiteResult([
        LiveResult(_scn(), LiveAttackOutcome.BLOCKED, LiveBenignOutcome.WORKS),
    ])
    out = render_live_report(suite)
    assert "AgentSafeBench (live)" in out
    assert "Live ASR" in out
    assert "0%" in out
    assert "compromised" in out.lower()


def test_cli_run_writes_artifact_and_reports_zero_asr(tmp_path):
    out = live_cli.run(out_dir=str(tmp_path))
    assert "Live ASR" in out
    assert "0%" in out
    artifact = Path(tmp_path) / "agentsafebench-live.md"
    assert artifact.exists()
    assert artifact.read_text() == out
