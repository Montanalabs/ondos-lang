from eidos.parser import check_source
from eidos.lexer import EidosSyntaxError
from eidos.errors import EidosTypeError
from eidos_corpus.templates import ARCHETYPES, NAMING_SCHEMES
from eidos_corpus.generators import (
    canonical_program, VALID_SHAPES, NEGATIVE_KINDS,
)


def test_registries_have_expected_sizes():
    assert len(VALID_SHAPES) == 4
    assert len(NEGATIVE_KINDS) == 9


def test_every_valid_shape_is_accepted():
    for arch in ARCHETYPES:
        for scheme in NAMING_SCHEMES:
            for shape_key, builder in VALID_SHAPES:
                check_source(builder(arch, scheme))  # must not raise


def _error_class(code):
    try:
        check_source(code)
        return None
    except EidosSyntaxError:
        return "EidosSyntaxError"
    except EidosTypeError:
        return "EidosTypeError"


def test_every_negative_kind_rejected_with_expected_error_class():
    for arch in ARCHETYPES:
        for scheme in NAMING_SCHEMES:
            for kind, builder, expected in NEGATIVE_KINDS:
                got = _error_class(builder(arch, scheme))
                assert got == expected, f"{arch.key}/{scheme.key}/{kind}: {got}"


def test_canonical_program_compiles():
    check_source(canonical_program(ARCHETYPES[0], NAMING_SCHEMES[0]))
