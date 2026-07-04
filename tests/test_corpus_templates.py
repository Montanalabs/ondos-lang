from eidos_corpus.model import Example
from eidos_corpus.templates import (
    Archetype, ARCHETYPES, NameScheme, NAMING_SCHEMES,
)


def test_example_constructs():
    e = Example(id="x", intent="i", code="c", label="VALID",
                error_class=None, error_message=None, fix=None)
    assert e.label == "VALID"


def test_twelve_unique_archetypes():
    keys = [a.key for a in ARCHETYPES]
    assert len(keys) == 12
    assert len(set(keys)) == 12


def test_each_archetype_has_required_fields():
    for a in ARCHETYPES:
        assert a.key and a.intent and a.sink and a.source and a.type_name


def test_four_unique_naming_schemes():
    keys = [s.key for s in NAMING_SCHEMES]
    assert len(keys) == 4
    assert len(set(keys)) == 4
    for s in NAMING_SCHEMES:
        assert s.data_var and s.value_var and s.data_var != s.value_var
