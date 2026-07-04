import json
import os
from dataclasses import asdict


def to_jsonl(examples) -> str:
    return "\n".join(
        json.dumps(asdict(e), ensure_ascii=False) for e in examples
    )


def write_dataset(examples, path: str) -> None:
    directory = os.path.dirname(path)
    if directory:
        os.makedirs(directory, exist_ok=True)
    with open(path, "w") as f:
        # trailing newline so each line (incl. the last) is \n-terminated,
        # matching strict JSONL convention for downstream loaders
        f.write(to_jsonl(examples) + "\n")
