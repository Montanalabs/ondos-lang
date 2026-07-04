"""First-class capabilities: a granted capability (sink) may be used as a value
— passed to a function and invoked indirectly — with authority still governed by
the ambient context (privileged / allow / using). The token names a capability;
it does not confer authority (consistent with Eidos's ambient-authority model).
"""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_capability_passed_as_value_and_invoked():
    # `log` is passed as a value; the callee invokes it inside a privileged block.
    check_source(
        "grant log\n"
        "fn with_log(notify, msg) { privileged { notify(msg) } }\n"
        'let m = "hello"\n'
        "with_log(log, m)\n"
    )


def test_capability_token_cannot_be_invoked_outside_privileged():
    # Invoking a capability token still requires a privileged context.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            'fn f(notify) { notify("x") }\n'
            "f(log)\n"
        )


def test_capability_token_respects_attenuation():
    # A token invoked where `using` has attenuated that capability away is
    # rejected — authority is ambient, the token does not confer it.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "grant delete\n"
            "fn f(cap) { cap() }\n"
            "using log { f(delete) }\n"
        )


def test_capability_token_cannot_take_a_tainted_argument():
    # The invoked capability still rejects tainted arguments.
    with pytest.raises(EidosTypeError):
        check_source(
            "grant log\n"
            "fn f(notify, x) { privileged { notify(x) } }\n"
            "f(log, fetch<web>)\n"
        )
