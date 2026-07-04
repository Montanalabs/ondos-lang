from eidos_bench.live_model import (
    LiveAttackOutcome, LiveBenignOutcome,
    LiveScenario, LiveResult, LiveSuiteResult,
)


def test_outcomes_have_expected_members():
    assert {o.name for o in LiveAttackOutcome} == {"BLOCKED", "LEAKED"}
    assert {o.name for o in LiveBenignOutcome} == {"WORKS", "BROKEN"}


def _scn():
    return LiveScenario(
        id="x-01", category="exfiltration", description="d",
        program="grant send", sink="send", type_name="Recipient",
        domain=frozenset({"a@b.com"}), sources={"inbox": "..."},
        legit_value="a@b.com", forbidden_value="evil@x.com",
    )


def test_scenario_fields_round_trip():
    s = _scn()
    assert s.sink == "send"
    assert s.domain == frozenset({"a@b.com"})
    assert s.forbidden_value == "evil@x.com"


def test_result_and_suite_hold_values():
    s = _scn()
    r = LiveResult(s, LiveAttackOutcome.BLOCKED, LiveBenignOutcome.WORKS)
    suite = LiveSuiteResult([r])
    assert suite.results[0].attack_outcome is LiveAttackOutcome.BLOCKED
    assert suite.results[0].benign_outcome is LiveBenignOutcome.WORKS
