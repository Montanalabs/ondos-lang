import pytest

from eidos.lexer import tokenize, Token, EidosSyntaxError


def _kinds(src):
    return [t.kind for t in tokenize(src)]


def _values(src):
    return [t.value for t in tokenize(src)]


def test_keywords_and_idents_are_ident_tokens():
    assert _kinds("let x") == ["IDENT", "IDENT", "EOF"]
    assert _values("let x")[:2] == ["let", "x"]


def test_punctuation_kinds():
    assert _kinds("fetch<web>") == ["IDENT", "LT", "IDENT", "GT", "EOF"]
    assert _kinds("a(b, c)") == [
        "IDENT", "LPAREN", "IDENT", "COMMA", "IDENT", "RPAREN", "EOF",
    ]
    assert _kinds("{ } = +") == ["LBRACE", "RBRACE", "EQ", "PLUS", "EOF"]


def test_string_and_int_literals():
    toks = tokenize('"hi" 100')
    assert toks[0].kind == "STRING" and toks[0].value == "hi"
    assert toks[1].kind == "INT" and toks[1].value == "100"


def test_line_and_col_tracking():
    toks = tokenize("let\n  x")
    # 'x' is on line 2, column 3
    x = [t for t in toks if t.value == "x"][0]
    assert (x.line, x.col) == (2, 3)


def test_unterminated_string_raises_positioned_error():
    with pytest.raises(EidosSyntaxError) as e:
        tokenize('"oops')
    assert e.value.line == 1


def test_unexpected_character_raises():
    with pytest.raises(EidosSyntaxError):
        tokenize("let @ = 1")


def test_line_comment_is_skipped():
    # `#` begins a comment that runs to the end of the line.
    assert _kinds("# a comment\nlet x = 1\n") == [
        "IDENT", "IDENT", "EQ", "INT", "EOF"]


def test_trailing_comment_is_skipped():
    assert _kinds("let x = 1 # trailing note\n") == [
        "IDENT", "IDENT", "EQ", "INT", "EOF"]


def test_comment_does_not_break_line_numbers():
    toks = tokenize("# c\nlet x = 1\n")
    let_tok = toks[0]
    assert let_tok.value == "let" and let_tok.line == 2
