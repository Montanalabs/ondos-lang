from dataclasses import dataclass


@dataclass(frozen=True)
class BaseType:
    """An ordinary type. `closed` means it has a finite, known set of values
    (enum, bounded id set, number, bool). Open types (free-form text) MUST NOT
    be allowed to cross the trust boundary via extract()."""
    name: str
    closed: bool


STR = BaseType("str", closed=False)
INT = BaseType("int", closed=True)
BOOL = BaseType("bool", closed=True)
UNIT = BaseType("unit", closed=True)
LIST = BaseType("list", closed=False)
RECORD = BaseType("record", closed=False)
MAP = BaseType("map", closed=False)
FUNC = BaseType("func", closed=True)  # a first-class function value


def one_of(name: str) -> BaseType:
    """A closed enumeration type — a finite, known set of permitted values."""
    return BaseType(name, closed=True)
