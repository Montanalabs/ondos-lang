"""String builtin primitives (pure, always-available). Since Eidos has no
char-level operations, string processing lives in builtins; the generic builtin
consequence envelope (trust join, confidence min) makes a string op on tainted
text stay tainted automatically."""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def _run(src):
    return run_source(src).env


def test_substring():
    assert _run('let s = substring("hello world", 0, 5)\n')["s"] == "hello"


def test_contains():
    assert _run('let a = contains("hello", "ell")\n')["a"] is True
    assert _run('let b = contains("hello", "zzz")\n')["b"] is False


def test_starts_and_ends_with():
    e = _run('let a = starts_with("hello", "he")\n'
             'let b = ends_with("hello", "lo")\n')
    assert e["a"] is True and e["b"] is True


def test_index_of():
    assert _run('let i = index_of("hello", "l")\n')["i"] == 2
    assert _run('let j = index_of("hello", "z")\n')["j"] == -1


def test_case_and_trim():
    e = _run('let u = to_upper("hi")\n'
             'let l = to_lower("HI")\n'
             'let t = trim("  hi  ")\n')
    assert e["u"] == "HI" and e["l"] == "hi" and e["t"] == "hi"


def test_replace():
    assert _run('let s = replace("a-b-c", "-", "_")\n')["s"] == "a_b_c"


def test_split():
    assert _run('let xs = split("a,b,c", ",")\n')["xs"] == ["a", "b", "c"]


def test_split_element_type_composes_with_len():
    # split returns a list; indexing/len must work on it.
    e = _run('let xs = split("a,b,c", ",")\n'
             'let n = len(xs)\n'
             'let first = xs[0]\n')
    assert e["n"] == 3 and e["first"] == "a"


# --- soundness: string ops on tainted text stay tainted --------------------

def test_string_op_on_tainted_stays_tainted():
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "let s = to_upper(fetch<web>)\n"
            "privileged { log(s) }\n"
        )


def test_contains_on_tainted_cannot_branch():
    # A predicate over untrusted text yields a tainted bool -> cannot drive
    # control flow (must extract first). This is the injection-safety crux.
    with pytest.raises(EidosTypeError):
        check_source('if contains(fetch<web>, "drop table") { }\n')


def test_builtin_usable_as_function_value():
    # A builtin can be passed as a first-class function value (e.g. mapped).
    r = run_source('import lists\nlet xs = map(to_upper, ["a", "b", "c"])\n')
    assert r.env["xs"] == ["A", "B", "C"]


def test_builtin_function_value_carries_trust():
    # Mapping a string builtin over a tainted list stays blocked at the sink.
    with pytest.raises(EidosTypeError):
        check_source(
            "import lists\ngrant log\n"
            "let xs = map(to_upper, fetch<web>)\n"
            "privileged { log(xs) }\n"
        )
