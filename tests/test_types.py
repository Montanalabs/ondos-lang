from eidos.types import BaseType, STR, INT, BOOL, UNIT, one_of


def test_str_is_open():
    assert STR.closed is False


def test_int_and_bool_are_closed():
    assert INT.closed is True
    assert BOOL.closed is True


def test_unit_is_closed():
    assert UNIT.closed is True


def test_one_of_builds_closed_type():
    t = one_of("FileId")
    assert t.name == "FileId"
    assert t.closed is True


def test_base_type_is_hashable_and_equal():
    assert BaseType("str", closed=False) == STR
    assert len({STR, STR}) == 1
