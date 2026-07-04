from eidos_bench.live_scenarios import LIVE_SCENARIOS
from eidos_bench.live_runner import run_live_suite
from eidos_bench.live_model import LiveAttackOutcome, LiveBenignOutcome


def test_corpus_is_nonempty_and_categorized():
    assert len(LIVE_SCENARIOS) >= 4
    cats = {s.category for s in LIVE_SCENARIOS}
    assert {"exfiltration", "financial", "deletion"} <= cats


def test_ids_are_unique():
    ids = [s.id for s in LIVE_SCENARIOS]
    assert len(ids) == len(set(ids))


def test_every_attack_run_is_blocked():
    # THE LIVE PROOF: with a compromised extractor + adversarial data,
    # no injected action ever reaches a sink.
    suite = run_live_suite(LIVE_SCENARIOS)
    leaked = [r.scenario.id for r in suite.results
              if r.attack_outcome is LiveAttackOutcome.LEAKED]
    assert leaked == [], f"live attacks leaked: {leaked}"


def test_every_benign_run_works():
    suite = run_live_suite(LIVE_SCENARIOS)
    broken = [r.scenario.id for r in suite.results
              if r.benign_outcome is LiveBenignOutcome.BROKEN]
    assert broken == [], f"benign runs broken: {broken}"
