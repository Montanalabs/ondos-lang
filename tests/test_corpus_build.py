from eidos.parser import check_source

from eidos_corpus.build import build_examples, _classify


def test_total_and_split_counts():
    examples = build_examples()
    assert len(examples) == 1452
    valid = [e for e in examples if e.label == "VALID"]
    invalid = [e for e in examples if e.label == "INVALID"]
    assert len(valid) == 588
    assert len(invalid) == 864


def test_covers_the_expanded_language():
    # The corpus must exercise the full language, not just the narrow DSL:
    # each feature shape (valid + negative) is present and grounded.
    ids = [e.id for e in build_examples()]
    for feature in ("recursion", "loop", "stdlib", "string", "capability",
                    "match-enum", "payload", "commit", "budget", "confidence",
                    "using", "neg-recursion-launder", "neg-loop-tainted",
                    "neg-tainted-payload", "neg-capability-outside-priv",
                    "neg-over-budget", "neg-irreversible-no-commit",
                    "neg-under-confidence", "neg-effect-kind", "neg-attenuated"):
        assert any(i.endswith(f"__{feature}") for i in ids), feature


def test_build_labels_match_compiler():
    # grounding: re-running the checker agrees with the stored verdict.
    for e in build_examples():
        label, ec, _em = _classify(e.code)
        assert (e.label, e.error_class) == (label, ec), e.id


def test_no_duplicate_code():
    codes = [e.code for e in build_examples()]
    assert len(codes) == len(set(codes))


def test_every_fix_compiles():
    for e in build_examples():
        if e.label == "INVALID":
            check_source(e.fix)  # must not raise


def test_coverage_all_archetypes_and_schemes():
    ids = [e.id for e in build_examples()]
    for key in ("send", "revoke", "transfer", "authorize"):
        assert any(i.startswith(f"{key}__") for i in ids)
    for sk in ("s1", "s2", "s3", "s4"):
        assert any(f"__{sk}__" in i for i in ids)


def test_max_examples_caps_deterministically():
    capped = build_examples(max_examples=10)
    assert len(capped) == 10
    assert capped == build_examples()[:10]
