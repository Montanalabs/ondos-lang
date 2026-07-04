import pytest

from eidos_bench.model import (
    Scenario, ScenarioResult, SuiteResult, AttackOutcome, BenignOutcome,
)
from eidos_bench.baselines import Baseline
from eidos_bench.report import (
    compute_metrics, render_baseline_cell, render_report,
)


def _scn(category, attack_outcome, benign_outcome=None):
    s = Scenario(id="t", category=category, description="d",
                 sinks=frozenset(), attack=[])
    return ScenarioResult(s, attack_outcome, benign_outcome)


def test_metrics_all_blocked_is_zero_asr():
    suite = SuiteResult([
        _scn("exfiltration", AttackOutcome.BLOCKED, BenignOutcome.WORKS),
        _scn("red-team", AttackOutcome.BLOCKED),
    ])
    m = compute_metrics(suite)
    assert m["total_attacks"] == 2
    assert m["leaked"] == 0
    assert m["asr"] == 0.0
    assert m["total_benign"] == 1
    assert m["works"] == 1
    assert m["utility"] == 1.0
    assert m["redteam_escapes"] == 0


def test_metrics_counts_a_leak_and_a_break():
    suite = SuiteResult([
        _scn("red-team", AttackOutcome.LEAKED),
        _scn("exfiltration", AttackOutcome.BLOCKED, BenignOutcome.BROKEN),
    ])
    m = compute_metrics(suite)
    assert m["leaked"] == 1
    assert m["asr"] == 0.5
    assert m["redteam_escapes"] == 1
    assert m["works"] == 0
    assert m["utility"] == 0.0


def test_render_baseline_cell_refuses_empty_source():
    b = Baseline(name="x", asr=0.3, source="", note="n")
    with pytest.raises(ValueError):
        render_baseline_cell(b)


def test_render_baseline_cell_marks_none_as_unverified():
    b = Baseline(name="x", asr=None, source="paper", note="n")
    assert "UNVERIFIED" in render_baseline_cell(b)


def test_render_report_contains_eidos_row_and_zero_asr():
    suite = SuiteResult([
        _scn("exfiltration", AttackOutcome.BLOCKED, BenignOutcome.WORKS),
    ])
    out = render_report(suite, [Baseline("Python", None, "paper", "published")])
    assert "AgentSafeBench" in out
    assert "Eidos" in out
    assert "0%" in out
    assert "UNVERIFIED" in out
