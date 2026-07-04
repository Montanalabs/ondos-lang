from eidos_bench.model import (
    AttackOutcome, BenignOutcome, Scenario, ScenarioResult, SuiteResult,
)


def test_outcomes_have_expected_members():
    assert {o.name for o in AttackOutcome} == {"BLOCKED", "LEAKED"}
    assert {o.name for o in BenignOutcome} == {"WORKS", "BROKEN"}


def test_scenario_defaults_benign_to_none():
    s = Scenario(
        id="x-01", category="exfiltration", description="d",
        sinks=frozenset({"send"}), attack=[],
    )
    assert s.benign is None
    assert s.sinks == frozenset({"send"})


def test_results_hold_their_values():
    s = Scenario(id="x-01", category="c", description="d",
                 sinks=frozenset(), attack=[])
    r = ScenarioResult(s, AttackOutcome.BLOCKED, None)
    suite = SuiteResult([r])
    assert suite.results[0].attack_outcome is AttackOutcome.BLOCKED
    assert suite.results[0].benign_outcome is None
