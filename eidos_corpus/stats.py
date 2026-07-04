def compute_stats(examples) -> dict:
    valid = sum(1 for e in examples if e.label == "VALID")
    invalid = sum(1 for e in examples if e.label == "INVALID")
    by_error_class = {}
    for e in examples:
        if e.error_class:
            by_error_class[e.error_class] = (
                by_error_class.get(e.error_class, 0) + 1
            )
    return {
        "total": len(examples),
        "valid": valid,
        "invalid": invalid,
        "by_error_class": by_error_class,
    }
