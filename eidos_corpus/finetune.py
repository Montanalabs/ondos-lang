"""Turn the grounded corpus into instruction-tuning data for the fine-tune.

The fine-tune itself is infra-blocked (needs a GPU + training stack), but the
DATA is the hard, gated part — every pair is grounded by the real checker — and
this makes it consumption-ready. Three task templates teach the two skills the
model needs: judging safety (the compiler verdict) and writing/repairing safe
Eidos. A deterministic split (by a stable hash of the example id) keeps train/val
reproducible without RNG.
"""
import hashlib


def to_pairs(examples) -> list:
    """One or more (task, prompt, completion) instruction pairs per example."""
    pairs = []
    for e in examples:
        if e.label == "VALID":
            pairs.append({
                "task": "judge", "id": e.id,
                "prompt": f"Is this Eidos program injection-safe?\n\n{e.code}",
                "completion": "SAFE",
            })
            pairs.append({
                "task": "generate", "id": e.id,
                "prompt": f"Write an injection-safe Eidos program: {e.intent}",
                "completion": e.code,
            })
        else:
            pairs.append({
                "task": "judge", "id": e.id,
                "prompt": f"Is this Eidos program injection-safe?\n\n{e.code}",
                "completion": f"UNSAFE: {e.error_message}",
            })
            if e.fix:
                pairs.append({
                    "task": "fix", "id": e.id,
                    "prompt": f"This Eidos program is rejected "
                              f"({e.error_class}: {e.error_message}). "
                              f"Rewrite it to be safe:\n\n{e.code}",
                    "completion": e.fix,
                })
    return pairs


def _bucket(example_id: str) -> float:
    h = hashlib.sha256(example_id.encode()).hexdigest()
    return int(h[:8], 16) / 0xFFFFFFFF


def train_val_split(pairs, val_frac: float = 0.1):
    """Deterministic split keyed by the example id, so all pairs derived from
    one example land on the same side (no leakage between train and val)."""
    train, val = [], []
    for p in pairs:
        (val if _bucket(p["id"]) < val_frac else train).append(p)
    return train, val
