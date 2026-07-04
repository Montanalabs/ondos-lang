"""String escape sequences: \n \t \\ \" (needed to write a lexer in Eidos)."""
from eidos.lexer import tokenize
from eidos.runtime import run_source


def _strval(src):
    return [t.value for t in tokenize(src) if t.kind == "STRING"][0]


def test_newline_escape():
    assert _strval('"a\\nb"') == "a\nb"


def test_tab_and_quote_and_backslash():
    assert _strval('"x\\ty"') == "x\ty"
    assert _strval('"a\\"b"') == 'a"b'
    assert _strval('"a\\\\b"') == "a\\b"


def test_escape_roundtrips_at_runtime():
    r = run_source('let s = "line1\\nline2"\nlet n = len(s)\n')
    assert r.env["s"] == "line1\nline2" and r.env["n"] == 11
