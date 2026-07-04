"""The blessed standard library — higher-order list functions shipped with the
toolchain and importable from any program (no resolver needed).

See docs/superpowers/specs/2026-06-30-eidos-stdlib-design.md.
"""
import pytest

from eidos.parser import check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


def test_stdlib_map_available_without_resolver():
    # The stdlib is part of the toolchain: `import lists` resolves even when no
    # filesystem/dict resolver is supplied.
    check_source(
        "import lists\n"
        "grant log\n"
        "fn inc(x) { return x + 1 }\n"
        "let ys = map(inc, [10, 20, 30])\n"
        "privileged { log(ys) }\n"
    )


def test_stdlib_map_runs():
    r = run_source(
        "import lists\n"
        "fn inc(x) { return x + 1 }\n"
        "let ys = map(inc, [10, 20, 30])\n"
    )
    assert r.env["ys"] == [11, 21, 31]


def test_stdlib_filter_runs():
    r = run_source(
        "import lists\n"
        "fn keep(x) { return x >= 20 }\n"
        "let ys = filter(keep, [10, 20, 30, 5, 40])\n"
    )
    assert r.env["ys"] == [20, 30, 40]


def test_stdlib_reduce_runs():
    r = run_source(
        "import lists\n"
        "fn mul(a, b) { return a * b }\n"
        "let p = reduce(mul, 1, [1, 2, 3, 4])\n"
    )
    assert r.env["p"] == 24


def test_stdlib_sum_runs():
    # sum is implemented IN the stdlib as reduce(add, 0, xs) — dogfooding both
    # first-class functions and recursion.
    r = run_source(
        "import lists\n"
        "let total = sum([3, 4, 5, 6])\n"
    )
    assert r.env["total"] == 18


def test_stdlib_compose_map_then_sum():
    r = run_source(
        "import lists\n"
        "fn dbl(x) { return x + x }\n"
        "let total = sum(map(dbl, [1, 2, 3, 4]))\n"
    )
    assert r.env["total"] == 20


# --- soundness: the stdlib carries the consequence system through -----------

def test_stdlib_over_trusted_data_reaches_sink():
    check_source(
        "import lists\n"
        "grant log\n"
        "let total = sum([1, 2, 3])\n"
        "privileged { log(total) }\n"
    )


def test_stdlib_over_tainted_data_is_rejected():
    # map over a tainted list cannot even compute: len(taintedList) is tainted,
    # so the loop's `i == len(xs)` would branch on tainted data -> rejected.
    with pytest.raises(EidosTypeError):
        check_source(
            "import lists\n"
            "grant log\n"
            "fn inc(x) { return x + 1 }\n"
            "let ys = map(inc, fetch<web>)\n"
            "privileged { log(ys) }\n"
        )


def test_stdlib_module_is_a_valid_library():
    # Importing the stdlib exercises _validate_module: it must be definitions
    # only (no grants/effects/statements). If it weren't, this would raise.
    check_source("import lists\nlet x = 1\n")


def test_commented_program_typechecks_and_runs():
    # Comments (#) are supported end-to-end; the documented stdlib still loads.
    r = run_source(
        "# demo: double then sum\n"
        "import lists\n"
        "fn dbl(x) { return x + x }  # a unary op\n"
        "let total = sum(map(dbl, [1, 2, 3]))  # = 12\n"
    )
    assert r.env["total"] == 12


def test_stdlib_helpers_are_private():
    # The fold helpers are module-private now, so a program may define its own
    # `add` (a common name) without colliding, and the stdlib still works.
    r = run_source(
        "import lists\n"
        "fn add(a, b) { return a * b }\n"
        "let mine = add(3, 4)\n"
        "let s = sum([1, 2, 3])\n"
    )
    assert r.env["mine"] == 12   # the user's add (multiply)
    assert r.env["s"] == 6       # stdlib sum, via its private _add


def test_stdlib_private_helper_not_callable():
    with pytest.raises(EidosTypeError):
        check_source("import lists\nlet r = _add(1, 2)\n")
