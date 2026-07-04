import json
from pathlib import Path

from eidos_corpus.__main__ import run


def test_run_writes_dataset_and_returns_stats(tmp_path):
    target = Path(tmp_path) / "eidos-corpus.jsonl"
    stats = run(path=str(target))
    assert target.exists()
    assert stats["total"] == 1452
    assert stats["valid"] == 588
    assert stats["invalid"] == 864
    lines = target.read_text().splitlines()
    assert len(lines) == 1452
    for line in lines:
        json.loads(line)  # must not raise


def test_run_respects_max_examples(tmp_path):
    target = Path(tmp_path) / "small.jsonl"
    stats = run(path=str(target), max_examples=20)
    assert stats["total"] == 20
    assert len(target.read_text().splitlines()) == 20
