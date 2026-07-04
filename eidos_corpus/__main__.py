import os

from .build import build_examples
from .dataset import write_dataset
from .stats import compute_stats

DEFAULT_PATH = os.path.join(
    "docs", "superpowers", "corpus", "eidos-corpus.jsonl"
)


def run(path: "str | None" = None, max_examples: "int | None" = None) -> dict:
    """Build the corpus, write the JSONL artifact, return the stats dict."""
    examples = build_examples(max_examples=max_examples)
    target = path or DEFAULT_PATH
    write_dataset(examples, target)
    return compute_stats(examples)


if __name__ == "__main__":
    stats = run()
    print(f"Wrote {stats['total']} examples "
          f"({stats['valid']} valid, {stats['invalid']} invalid) "
          f"to {DEFAULT_PATH}")
    print("By error class:", stats["by_error_class"])
