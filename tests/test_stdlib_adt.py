"""Stdlib `option` and `result` modules — idiomatic helpers over the payload-
carrying variant types. Dogfoods ADTs + first-class functions; the consequence
system carries through (a tainted payload can't be unwrapped to a sink)."""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def _env(src):
    return run_source(src).env


def test_option_unwrap_or():
    e = _env("import option\n"
             "let a = opt_unwrap_or(Some(5), 0)\n"
             "let b = opt_unwrap_or(None, 99)\n")
    assert e["a"] == 5 and e["b"] == 99


def test_option_is_some():
    e = _env("import option\n"
             "let a = opt_is_some(Some(1))\n"
             "let b = opt_is_some(None)\n")
    assert e["a"] is True and e["b"] is False


def test_option_map():
    e = _env("import option\n"
             "fn dbl(x) { return x + x }\n"
             "let o = opt_map(dbl, Some(21))\n"
             "let v = opt_unwrap_or(o, 0)\n")
    assert e["v"] == 42


def test_result_is_ok_and_unwrap():
    e = _env("import result\n"
             "let a = res_is_ok(Ok(1))\n"
             'let b = res_unwrap_or(Err("bad"), 7)\n')
    assert e["a"] is True and e["b"] == 7


def test_result_map_preserves_err():
    e = _env("import result\n"
             "fn inc(x) { return x + 1 }\n"
             'let r = res_map(inc, Err("nope"))\n'
             'let out = res_unwrap_or(r, "was-err")\n')
    assert e["out"] == "was-err"


# --- soundness: a tainted payload cannot be unwrapped to a sink -------------

def test_tainted_option_payload_cannot_reach_sink():
    with pytest.raises(EidosTypeError):
        check_source(
            "import option\n"
            "grant log\n"
            "let o = Some(fetch<web>)\n"
            'let v = opt_unwrap_or(o, "safe")\n'
            "privileged { log(v) }\n"
        )


def test_module_helpers_are_private():
    # opt_map etc. are public; there are no leaked private helpers to call.
    check_source("import option\nimport result\nlet x = 1\n")
