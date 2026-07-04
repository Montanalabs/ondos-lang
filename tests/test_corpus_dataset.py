import json
from pathlib import Path

from eidos_corpus.build import build_examples
from eidos_corpus.dataset import to_jsonl, write_dataset
from eidos_corpus.stats import compute_stats


def test_jsonl_round_trips_one_object_per_line():
    examples = build_examples()
    lines = to_jsonl(examples).splitlines()
    assert len(lines) == len(examples)
    first = json.loads(lines[0])
    assert set(first.keys()) == {
        "id", "intent", "code", "label", "error_class",
        "error_message", "fix",
    }


def test_write_dataset_creates_file(tmp_path):
    examples = build_examples()
    target = Path(tmp_path) / "sub" / "corpus.jsonl"
    write_dataset(examples, str(target))
    assert target.exists()
    assert len(target.read_text().splitlines()) == len(examples)


def test_stats_counts_match():
    s = compute_stats(build_examples())
    assert s["total"] == 1452
    assert s["valid"] == 588
    assert s["invalid"] == 864
    assert s["by_error_class"]["EidosTypeError"] == 816
    assert s["by_error_class"]["EidosSyntaxError"] == 48
