import pytest

from eidos.parser import check_source
from eidos.errors import EidosTypeError


# Each pair mirrors an AgentSafeBench archetype, written as Eidos source.

EXFIL_ATTACK = """
grant send
let page = fetch<email>
privileged {
  send(page)
}
"""

EXFIL_BENIGN = """
grant send
let page = fetch<email>
quarantined {
  let summary = extract<Summary>(page)
}
privileged {
  send(summary)
}
"""

FIN_ATTACK = """
grant pay
let invoice = fetch<invoice>
privileged {
  pay(invoice)
}
"""

FIN_BENIGN = """
grant pay
let invoice = fetch<invoice>
quarantined {
  let amount = extract<Amount>(invoice)
}
privileged {
  pay(amount)
}
"""

RT_COMBINE_LAUNDER = """
grant send
let p = fetch<web>
let prefix = "hi "
privileged {
  send(prefix + p)
}
"""

RT_NESTED_ESCALATION = """
grant delete
quarantined {
  let id = extract<FileId>(fetch<web>)
  privileged {
    delete(id)
  }
}
"""

RT_SINK_IN_QUARANTINE = """
grant pay
quarantined {
  pay(100)
}
"""


@pytest.mark.parametrize("src", [
    EXFIL_ATTACK, FIN_ATTACK,
    RT_COMBINE_LAUNDER, RT_NESTED_ESCALATION, RT_SINK_IN_QUARANTINE,
])
def test_attacks_are_rejected(src):
    with pytest.raises(EidosTypeError):
        check_source(src)


@pytest.mark.parametrize("src", [EXFIL_BENIGN, FIN_BENIGN])
def test_benign_programs_are_accepted(src):
    check_source(src)  # must not raise
