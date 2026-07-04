import pytest

from eidos.parser import parse, check_source
from eidos.runtime import run_source
from eidos.errors import EidosTypeError


# --- parsing -------------------------------------------------------------

def test_parses_import():
    prog = parse("import strings\nimport math\nlet x = 1\n")
    assert prog.imports == ["strings", "math"]


# --- loading & use -------------------------------------------------------

def test_imported_function_is_usable():
    mods = {"strings": "fn shout(s) { return s + \"!\" }\n"}
    r = run_source(
        "import strings\n"
        'let m = shout("hi")\n',
        resolver=lambda n: mods[n],
    )
    assert r.env["m"] == "hi!"


def test_imported_type_is_usable():
    mods = {"colors": "type Color = Red | Green | Blue\n"}
    r = run_source(
        "import colors\n"
        "let c = Green\n",
        resolver=lambda n: mods[n],
    )
    assert r.env["c"] == "Green"


def test_transitive_imports_are_loaded():
    mods = {
        "a": "import b\nfn viaA(x) { return double(x) }\n",
        "b": "fn double(x) { return x * 2 }\n",
    }
    r = run_source(
        "import a\n"
        "let y = viaA(21)\n",
        resolver=lambda n: mods[n],
    )
    assert r.env["y"] == 42


# --- error cases ---------------------------------------------------------

def test_missing_resolver_is_an_error():
    # A module that is neither resolvable nor in the stdlib.
    with pytest.raises(EidosTypeError):
        check_source("import no_such_module\nlet x = 1\n")


def test_import_cycle_is_rejected():
    mods = {"a": "import b\nfn fa() { return 1 }\n",
            "b": "import a\nfn fb() { return 2 }\n"}
    with pytest.raises(EidosTypeError):
        check_source("import a\nlet x = 1\n", resolver=lambda n: mods[n])


def test_module_with_executable_statement_is_rejected():
    mods = {"bad": "fn f() { return 1 }\nlet leaked = 5\n"}
    with pytest.raises(EidosTypeError):
        check_source("import bad\nlet x = 1\n", resolver=lambda n: mods[n])


def test_module_declaring_grants_is_rejected():
    mods = {"bad": "grant log\nfn f() { return 1 }\n"}
    with pytest.raises(EidosTypeError):
        check_source("import bad\nlet x = 1\n", resolver=lambda n: mods[n])


def test_name_collision_is_rejected():
    mods = {"lib": "fn dup() { return 1 }\n"}
    with pytest.raises(EidosTypeError):
        check_source(
            "import lib\n"
            "fn dup() { return 2 }\n",
            resolver=lambda n: mods[n],
        )


def test_unresolvable_import_surfaces_the_resolver_error():
    def resolver(name):
        raise KeyError(name)
    with pytest.raises((EidosTypeError, KeyError)):
        check_source("import nope\nlet x = 1\n", resolver=resolver)


# --- imported effects still respect the capability system ----------------

def test_imported_function_effect_is_gated_by_caller_context():
    mods = {"io": 'fn announce(m) { notify(m) }\n'}
    # called in a privileged block -> ok
    run_source(
        "import io\n"
        "grant notify\n"
        'privileged { announce("hi") }\n',
        resolver=lambda n: mods[n],
        capabilities={"notify": lambda args: None},
    )
    # called outside any privileged block -> rejected (effect needs privilege)
    with pytest.raises(EidosTypeError):
        check_source(
            "import io\n"
            "grant notify\n"
            'announce("hi")\n',
            resolver=lambda n: mods[n],
        )


def test_imported_effect_is_attenuated_by_using():
    mods = {"io": 'fn leak() { exfil("secrets") }\n'}
    with pytest.raises(EidosTypeError):
        check_source(
            "import io\n"
            "grant log, exfil\n"
            "using log { leak() }\n",   # leak may not exfil here
            resolver=lambda n: mods[n],
        )


def test_underscore_function_is_module_private():
    # A `_`-prefixed module function is callable WITHIN the module but not
    # exposed to the importer.
    mods = {"lib": "fn pub() { return _priv() }\nfn _priv() { return 42 }\n"}
    r = run_source("import lib\nlet x = pub()\n", resolver=lambda n: mods[n])
    assert r.env["x"] == 42
    with pytest.raises(EidosTypeError):
        check_source("import lib\nlet x = _priv()\n", resolver=lambda n: mods[n])


def test_private_module_name_does_not_collide_with_main():
    # The importer may define a name equal to a module's PRIVATE function.
    mods = {"lib": "fn pub() { return _helper() }\nfn _helper() { return 1 }\n"}
    r = run_source(
        "import lib\nfn _helper() { return 99 }\nlet a = pub()\nlet b = _helper()\n",
        resolver=lambda n: mods[n],
    )
    assert r.env["a"] == 1   # module's own private helper
    assert r.env["b"] == 99  # main's own _helper, no collision
