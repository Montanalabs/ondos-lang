from eidos_bench.baselines import Baseline, PYTHON_AGENTDOJO, BASELINES


def test_baseline_has_nonempty_source():
    # The honesty rule: every baseline must cite a source.
    for b in BASELINES:
        assert b.source.strip(), f"baseline {b.name} missing source"


def test_python_baseline_asr_is_none_or_a_fraction():
    asr = PYTHON_AGENTDOJO.asr
    assert asr is None or (0.0 <= asr <= 1.0)


def test_python_baseline_note_marks_it_published():
    assert "not re-run" in PYTHON_AGENTDOJO.note.lower()
