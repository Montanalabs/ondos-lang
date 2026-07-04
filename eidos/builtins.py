"""Pure built-in primitive operations.

Builtins are language primitives in call form: always available (no import, no
grant), pure (no effect, no capability, no context requirement). Their
consequence envelope (trust-join, confidence-min, zero cost) is applied
*generically* by the checker — each builtin's own `check` only validates
ordinary types — so new builtins are sound by construction.

This module imports only from `types`/`errors` (no checker/runtime), so the
`check` callbacks read arg attributes (`.base_type`, `.element_type`) by duck
typing without an import cycle.
"""
from dataclasses import dataclass
from typing import Callable

from .errors import EidosTypeError
from .types import BaseType, BOOL, INT, STR, LIST, MAP, UNIT


@dataclass(frozen=True)
class Builtin:
    name: str
    arity: int
    # check(arg_typed_values) -> (result_base_type, result_element_type|None)
    check: Callable
    # impl(arg_values) -> value
    impl: Callable


def _check_len(args):
    if args[0].base_type not in (STR, LIST, MAP):
        raise EidosTypeError("len() expects a string, list, or map")
    return (INT, None)


def _check_append(args):
    if args[0].base_type != LIST:
        raise EidosTypeError("append() expects a list as its first argument")
    # An empty list has no element type yet; it takes the appended element's
    # type so that lists built up from `[]` (e.g. the stdlib map/filter) carry a
    # precise element type. (Trust still joins generically across both args.)
    elem = args[0].element_type
    if elem is None or elem == UNIT:
        elem = args[1].base_type
    return (LIST, elem)


def _check_concat(args):
    if args[0].base_type != LIST or args[1].base_type != LIST:
        raise EidosTypeError("concat() expects two lists")
    elem = args[0].element_type
    if elem is None or elem == UNIT:
        elem = args[1].element_type
    return (LIST, elem)


def _require_ints(name, args):
    for a in args:
        if a.base_type != INT:
            raise EidosTypeError(f"{name}() expects int argument(s)")
    return (INT, None)


# --- string primitives (Eidos has no char-level ops, so these are builtins) --

def _require_strs(name, args):
    for a in args:
        if a.base_type != STR:
            raise EidosTypeError(f"{name}() expects string argument(s)")


def _check_substring(args):
    if (args[0].base_type != STR or args[1].base_type != INT
            or args[2].base_type != INT):
        raise EidosTypeError("substring() expects (string, int, int)")
    return (STR, None)


def _str_str_to(name, result):
    def check(args):
        _require_strs(name, args)
        return (result, None)
    return check


# --- map primitives --------------------------------------------------------

def _require_map(name, args):
    if args[0].base_type != MAP:
        raise EidosTypeError(f"{name}() expects a map as its first argument")


def _check_keys(args):
    _require_map("keys", args)
    return (LIST, STR)


def _check_values(args):
    _require_map("values", args)
    elem = args[0].element_type
    return (LIST, elem if elem not in (None, UNIT) else STR)


def _check_has_key(args):
    _require_map("has_key", args)
    return (BOOL, None)


def _check_get_or(args):
    _require_map("get_or", args)
    elem = args[0].element_type
    return (elem if elem not in (None, UNIT) else args[2].base_type, None)


BUILTINS: dict[str, Builtin] = {
    "len": Builtin("len", 1, _check_len, lambda a: len(a[0])),
    "append": Builtin("append", 2, _check_append, lambda a: a[0] + [a[1]]),
    "concat": Builtin("concat", 2, _check_concat, lambda a: a[0] + a[1]),
    "abs": Builtin("abs", 1, lambda a: _require_ints("abs", a),
                   lambda a: abs(a[0])),
    "min": Builtin("min", 2, lambda a: _require_ints("min", a),
                   lambda a: min(a[0], a[1])),
    "max": Builtin("max", 2, lambda a: _require_ints("max", a),
                   lambda a: max(a[0], a[1])),
    "mod": Builtin("mod", 2, lambda a: _require_ints("mod", a),
                   lambda a: a[0] % a[1]),
    "substring": Builtin("substring", 3, _check_substring,
                         lambda a: a[0][a[1]:a[2]]),
    "contains": Builtin("contains", 2, _str_str_to("contains", BOOL),
                        lambda a: a[1] in a[0]),
    "starts_with": Builtin("starts_with", 2, _str_str_to("starts_with", BOOL),
                           lambda a: a[0].startswith(a[1])),
    "ends_with": Builtin("ends_with", 2, _str_str_to("ends_with", BOOL),
                         lambda a: a[0].endswith(a[1])),
    "index_of": Builtin("index_of", 2, _str_str_to("index_of", INT),
                        lambda a: a[0].find(a[1])),
    "to_upper": Builtin("to_upper", 1, _str_str_to("to_upper", STR),
                        lambda a: a[0].upper()),
    "to_lower": Builtin("to_lower", 1, _str_str_to("to_lower", STR),
                        lambda a: a[0].lower()),
    "trim": Builtin("trim", 1, _str_str_to("trim", STR),
                    lambda a: a[0].strip()),
    "replace": Builtin("replace", 3, _str_str_to("replace", STR),
                       lambda a: a[0].replace(a[1], a[2])),
    "split": Builtin("split", 2,
                     lambda a: (_require_strs("split", a) or (LIST, STR)),
                     lambda a: a[0].split(a[1])),
    "keys": Builtin("keys", 1, _check_keys, lambda a: list(a[0].keys())),
    "values": Builtin("values", 1, _check_values, lambda a: list(a[0].values())),
    "has_key": Builtin("has_key", 2, _check_has_key, lambda a: a[1] in a[0]),
    "get_or": Builtin("get_or", 3, _check_get_or,
                      lambda a: a[0].get(a[1], a[2])),
}
