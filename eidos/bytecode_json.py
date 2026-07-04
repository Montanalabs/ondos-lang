"""Serialize compiled Eidos bytecode to portable JSON for the native (Rust) VM.

The chunk dict produced by `eidos.bytecode.compile_source` is already close to
JSON-shaped — instruction tuples become arrays, `None` becomes `null`. This
centralizes the conversion (and flattens the tuple operands, e.g. MAKEREC's
field-name tuple) so the native `eidos` binary can execute a program with no
Python at runtime.
"""
import json


def to_json(chunks) -> str:
    """Return the JSON text the native VM reads (as its `chunks` field)."""
    return json.dumps(_norm(chunks))


def payload(chunks, *, inputs=None, sources=None) -> str:
    """Full stdin payload for the native VM: chunks plus optional capability
    return values (`inputs`, e.g. an input-capability's result) and `sources`
    (for `fetch`)."""
    obj = {"chunks": _norm(chunks)}
    if inputs:
        obj["inputs"] = inputs
    if sources:
        obj["sources"] = sources
    return json.dumps(obj)


def _norm(chunks):
    return {
        name: {
            "instrs": [[_lit(x) for x in instr] for instr in chunk["instrs"]],
            "params": list(chunk["params"]),
        }
        for name, chunk in chunks.items()
    }


def _lit(x):
    # Operands are op strings, names, ints, bools, None, or tuples (MAKEREC's
    # field-name list) — all JSON-native once tuples are flattened to arrays.
    if isinstance(x, tuple):
        return [_lit(e) for e in x]
    return x
