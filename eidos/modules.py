"""Module loading — resolve `import`s into a flat list of definitions.

The language core stays pure: imports are resolved through a caller-supplied
`resolver(name) -> source_text` seam (the CLI reads files; tests pass a dict),
so the checker/runtime never touch the filesystem. A module is a *library* —
only `fn` / `type` definitions (and its own imports); it may not declare grants,
budgets, policies, effects, or executable statements.
"""
import dataclasses
import os

from . import ast
from .errors import EidosTypeError

_DEF_TYPES = (ast.FnDef, ast.TypeDef)


def _is_private(name: str) -> bool:
    # A leading underscore marks a module-private function: callable within its
    # module, but not exposed to importers (and mangled to an unforgeable key so
    # it can neither collide with nor be called by the importing program).
    return name.startswith("_")


def _local_names(fndef) -> set:
    names = set(fndef.params)
    _gather_lets(fndef.body, names)
    return names


def _gather_lets(node, names: set) -> None:
    if isinstance(node, (list, tuple)):
        for x in node:
            _gather_lets(x, names)
    elif isinstance(node, ast.Node):
        if isinstance(node, ast.Let):
            names.add(node.name)
        for f in dataclasses.fields(node):
            _gather_lets(getattr(node, f.name), names)


def _rewrite_refs(node, rename: dict, locals_: set) -> None:
    # Rewrite references (calls and value-position uses) to a module's private
    # functions into their mangled keys, skipping names shadowed by a local.
    if isinstance(node, (list, tuple)):
        for x in node:
            _rewrite_refs(x, rename, locals_)
        return
    if not isinstance(node, ast.Node):
        return
    if isinstance(node, (ast.SinkCall, ast.Var)) \
            and node.name in rename and node.name not in locals_:
        node.name = rename[node.name]
    for f in dataclasses.fields(node):
        _rewrite_refs(getattr(node, f.name), rename, locals_)

# The blessed standard library ships with the toolchain and is importable from
# any program without a resolver (it is part of the language, like the builtins).
_STDLIB_DIR = os.path.join(os.path.dirname(__file__), "stdlib")


def _read_stdlib(name: str):
    path = os.path.join(_STDLIB_DIR, f"{name}.do")
    if os.path.isfile(path):
        with open(path, encoding="utf-8") as f:
            return f.read()
    return None


def _def_name(node):
    return node.name


def _validate_module(name: str, program) -> None:
    for node in program.body:
        if not isinstance(node, _DEF_TYPES):
            raise EidosTypeError(
                f"module '{name}' may only contain function and type "
                f"definitions (found a {type(node).__name__})"
            )
    if (program.sinks or program.budget is not None or program.costs
            or program.irreversible or program.confidence_req or program.kinds
            or program.allowed_kinds is not None):
        raise EidosTypeError(
            f"module '{name}' may not declare grants, a budget, an allow "
            f"policy, or effect metadata — a module is a library, not a program"
        )


def load_imports(program, resolver) -> list:
    """Transitively resolve `program`'s imports into a flat list of FnDef/
    TypeDef nodes. Detects missing resolver, cycles, bad modules, and name
    collisions (across modules and with the main program)."""
    # Local import to avoid a cycle: parser imports this module.
    from .parser import parse

    defs: list = []
    defined: dict[str, str] = {}   # def name -> origin (for collision errors)
    loaded: set[str] = set()

    def claim(node, origin: str) -> None:
        nm = _def_name(node)
        if nm in defined:
            raise EidosTypeError(
                f"name collision: '{nm}' is defined by both {defined[nm]} and "
                f"{origin}"
            )
        defined[nm] = origin

    def load(name: str, stack: tuple) -> None:
        if name in loaded:
            return
        if name in stack:
            chain = " -> ".join(stack + (name,))
            raise EidosTypeError(f"import cycle: {chain}")
        # Resolve the program's own modules first (a local file may intentionally
        # shadow a stdlib name), then fall back to the blessed standard library,
        # which is always available even when no resolver was supplied.
        source = None
        if resolver is not None:
            try:
                source = resolver(name)
            except EidosTypeError:
                raise
            except (FileNotFoundError, KeyError):
                source = None  # a resolver miss -> try the stdlib
            except Exception as e:
                raise EidosTypeError(f"cannot resolve import '{name}': {e}")
        if source is None:
            source = _read_stdlib(name)
        if source is None:
            raise EidosTypeError(
                f"cannot import '{name}': no '{name}.do' in the program's "
                f"directory or the standard library"
            )
        module = parse(source)
        _validate_module(name, module)
        for imp in module.imports:
            load(imp, stack + (name,))
        loaded.add(name)
        # Mangle this module's private functions to unforgeable keys ('#' can't
        # appear in a source identifier) and rewrite the module's own references
        # to them. Public functions and types keep plain names (collision-
        # checked); private ones are skipped (their keys are unique).
        rename = {d.name: f"{name}#{d.name}" for d in module.body
                  if isinstance(d, ast.FnDef) and _is_private(d.name)}
        if rename:
            for d in module.body:
                if isinstance(d, ast.FnDef):
                    _rewrite_refs(d.body, rename, _local_names(d))
        for node in module.body:
            if isinstance(node, ast.FnDef) and node.name in rename:
                node.name = rename[node.name]  # private: mangle, no collision
            else:
                claim(node, f"module '{name}'")
            defs.append(node)

    for imp in program.imports:
        load(imp, ())

    # Surface collisions between imported defs and the main program's own defs.
    for node in program.body:
        if isinstance(node, _DEF_TYPES):
            claim(node, "the main program")

    return defs
