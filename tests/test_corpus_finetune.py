import json
from eidos_corpus.build import build_examples
from eidos_corpus.finetune import to_pairs, train_val_split


def test_pairs_cover_both_skills_and_are_grounded():
    ex = build_examples()
    pairs = to_pairs(ex)
    tasks = {p["task"] for p in pairs}
    assert tasks == {"judge", "generate", "fix"}
    # every example yields at least one judge pair
    assert sum(1 for p in pairs if p["task"] == "judge") == len(ex)
    # UNSAFE completions carry the real (positioned) error message
    unsafe = [p for p in pairs if p["completion"].startswith("UNSAFE")]
    assert unsafe and any("line" in p["completion"] for p in unsafe)


def test_split_is_deterministic_and_leak_free():
    pairs = to_pairs(build_examples())
    tr1, va1 = train_val_split(pairs)
    tr2, va2 = train_val_split(pairs)
    assert [p["id"] for p in va1] == [p["id"] for p in va2]  # deterministic
    # no example id appears in both train and val (no leakage)
    assert not ({p["id"] for p in tr1} & {p["id"] for p in va1})
    assert 0 < len(va1) < len(pairs)
