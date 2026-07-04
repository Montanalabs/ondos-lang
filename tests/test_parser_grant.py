import pytest

from eidos.parser import parse, check_source
from eidos.lexer import EidosSyntaxError
from eidos.errors import EidosTypeError


def test_grant_populates_sinks():
    prog = parse("grant delete, pay")
    assert prog.sinks == frozenset({"delete", "pay"})
    assert prog.body == []


SAFE = """
grant delete
let page = fetch<web>
quarantined {
  let id = extract<FileId>(page)
}
privileged {
  delete(id)
}
"""

ATTACK = """
grant send
let page = fetch<email>
privileged {
  send(page)
}
"""

OPEN_TYPE = """
let page = fetch<web>
quarantined {
  extract<str>(page)
}
"""


def test_check_source_accepts_safe_program():
    check_source(SAFE)  # must not raise


def test_check_source_rejects_direct_tainted_to_sink():
    with pytest.raises(EidosTypeError):
        check_source(ATTACK)


def test_check_source_rejects_open_type_extract():
    with pytest.raises(EidosTypeError):
        check_source(OPEN_TYPE)


def test_check_source_rejects_unregistered_sink():
    # 'send' is never granted -> unknown sink
    with pytest.raises(EidosTypeError):
        check_source('privileged {\n  send("x")\n}')


def test_unclosed_block_is_syntax_error():
    with pytest.raises(EidosSyntaxError):
        parse("quarantined {")
