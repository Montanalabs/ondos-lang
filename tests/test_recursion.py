import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError
from eidos.trust import Tainted, Trusted

# A terminating recursive function that branches on a trusted parameter.
LOOP = (
    "fn loop(flag) {\n"
    '  if flag == "stop" {\n'
    '    return "ok"\n'
    "  } else {\n"
    '    return loop("stop")\n'
    "  }\n"
    "}\n"
)


def test_recursion_typechecks():
    check_source(LOOP + 'let r = loop("go")\n')


def test_trusted_recursive_result_reaches_sink():
    # With the ascending fixpoint (replacing conservative over-tainting), a
    # recursion that branches on a trusted parameter and returns trusted
    # literals converges to Trusted and so may reach a sink. Adversarial cases
    # (taint laundered through recursion) live in test_recursion_fixpoint.py.
    check_source(
        "grant delete\n"
        + LOOP
        + 'let r = loop("go")\n'
        + "privileged { delete(r) }\n"
    )


def test_terminating_recursion_runs():
    # Conservative checking does not stop a terminating recursion from running.
    r = run_source(LOOP + 'let r = loop("go")\n')
    assert r.env["r"] == "ok"


def test_mutual_recursion_typechecks():
    check_source(
        'fn ping(x) { if x == "0" { return "done" } else { return pong(x) } }\n'
        'fn pong(x) { return ping("0") }\n'
        'let r = ping("1")\n'
    )
