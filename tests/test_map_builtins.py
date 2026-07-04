"""Map builtins: keys, values, has_key, get_or (primitive map operations)."""
import pytest
from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_keys_and_values():
    e = run_source('let m = map{"a": 1, "b": 2}\nlet ks = keys(m)\nlet vs = values(m)\n').env
    assert sorted(e["ks"]) == ["a", "b"] and sorted(e["vs"]) == [1, 2]


def test_has_key():
    e = run_source('let m = map{"a": 1}\nlet x = has_key(m, "a")\nlet y = has_key(m, "z")\n').env
    assert e["x"] is True and e["y"] is False


def test_get_or():
    e = run_source('let m = map{"a": 1}\nlet x = get_or(m, "a", 0)\nlet y = get_or(m, "z", 99)\n').env
    assert e["x"] == 1 and e["y"] == 99


def test_map_builtin_on_tainted_stays_tainted():
    with pytest.raises(EidosTypeError):
        check_source('grant log\nlet m = map{"a": fetch<web>}\nlet vs = values(m)\nprivileged { log(vs) }\n')
