import pytest

from eidos.parser import parse
from eidos.lexer import EidosSyntaxError


@pytest.mark.parametrize("word", [
    "let", "grant", "quarantined", "privileged", "fetch", "extract",
])
def test_reserved_word_cannot_be_a_let_name(word):
    with pytest.raises(EidosSyntaxError):
        parse(f"let {word} = 1")


def test_reserved_word_cannot_be_used_as_a_bare_identifier():
    # a stray keyword in expression position is a syntax error, not a Var
    with pytest.raises(EidosSyntaxError):
        parse("let x = let")


def test_ordinary_identifiers_still_work():
    # sanity: non-reserved names are unaffected
    prog = parse("let page = fetch<web>")
    assert prog.body[0].name == "page"
