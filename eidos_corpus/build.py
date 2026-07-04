from eidos.parser import check_source
from eidos.lexer import EidosSyntaxError
from eidos.errors import EidosTypeError

from .templates import ARCHETYPES, NAMING_SCHEMES
from .generators import (
    canonical_program, VALID_SHAPES, NEGATIVE_KINDS,
    FEATURE_VALID_SHAPES, FEATURE_NEGATIVE_SHAPES,
)
from .model import Example


def _classify(code: str):
    """Run the real checker; the label IS the compiler verdict."""
    try:
        check_source(code)
        return ("VALID", None, None)
    except EidosSyntaxError as e:
        return ("INVALID", "EidosSyntaxError", str(e))
    except EidosTypeError as e:
        return ("INVALID", "EidosTypeError", str(e))


def build_examples(max_examples=None) -> list:
    seen = set()
    examples = []

    def _add(example_id, intent, code, fix):
        if code in seen:
            return
        seen.add(code)
        label, ec, em = _classify(code)
        examples.append(Example(
            id=example_id, intent=intent, code=code, label=label,
            error_class=ec, error_message=em, fix=fix,
        ))

    for arch in ARCHETYPES:
        for scheme in NAMING_SCHEMES:
            for shape_key, builder in VALID_SHAPES + FEATURE_VALID_SHAPES:
                _add(f"{arch.key}__{scheme.key}__{shape_key}",
                     arch.intent, builder(arch, scheme), None)
            fix = canonical_program(arch, scheme)
            for kind, builder, _expected in NEGATIVE_KINDS:
                _add(f"{arch.key}__{scheme.key}__{kind}",
                     arch.intent, builder(arch, scheme), fix)
            for kind, builder in FEATURE_NEGATIVE_SHAPES:
                _add(f"{arch.key}__{scheme.key}__{kind}",
                     arch.intent, builder(arch, scheme), fix)

    if max_examples is not None:
        examples = examples[:max_examples]
    return examples
