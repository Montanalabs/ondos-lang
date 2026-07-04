"""The Eidos command-line toolchain.

This module owns ALL I/O (argv, file reads/writes, stdout/stderr, exit codes);
the language itself lives in the pure `check_source`/`run_source` API. Mirrors
the sentinel CLI conventions: a hand-rolled switch dispatcher, exit-code-as-
result (0 = safe/ok), and a "config is code" harness for `run`.
"""
import importlib.util
import os
import sys

from .parser import check_source, check_source_all
from .transpile import transpile_source
from .runtime import run_source, EidosRuntimeError
from .lexer import EidosSyntaxError
from .errors import EidosTypeError

VERSION = "0.1.0"

HELP = """eidos - the Eidos language toolchain

Usage: eidos <command> [args]

Commands:
  check <file.do>               Type-check a program (exit 0 if safe)
  run <file.do> [--harness H]   Run a program (H = a Python harness module)
  build <file.do>               Transpile a checked program to a .py module
  emit-bytecode <file.do>       Emit portable bytecode JSON (for the native VM)
  new <file.do>                 Scaffold a starter program
  version                       Print the version
  help                          Show this help
"""

SCAFFOLD = """# An Eidos starter. Eidos makes TRUST first-class: untrusted (tainted) data
# cannot reach a privileged action unless it first crosses the `extract`
# boundary inside a `quarantined` block. Run `eidos check` on this file, then
# try to `delete(page)` directly and watch it be rejected.

grant delete

# `fetch<web>` is UNTRUSTED data (a web page, a tool result, an email...).
let page = fetch<web>

# A quarantined block is the only place tainted data may become trusted, and
# only by extracting it into a closed (finite) type — never as free-form text.
quarantined {
  let id = extract<FileId>(page)
}

# A privileged block holds capabilities. It may use the trusted `id`; touching
# the raw tainted `page` here would be a type error.
privileged {
  delete(id)
}
"""


# --- demo runtime environment (used by `run` with no --harness) ----------
# These mappings answer for ANY key so a program runs out of the box. They
# override __bool__ so `x or {}` in the runtime does not discard them.

class _DemoSources(dict):
    def __bool__(self):
        return True

    def __contains__(self, key):
        return True

    def __getitem__(self, key):
        return f"<{key} data>"


class _DemoCapabilities(dict):
    def __bool__(self):
        return True

    def __contains__(self, key):
        return True

    def __getitem__(self, key):
        def handler(args, _name=key):
            shown = ", ".join(repr(a) for a in args)
            print(f"  [effect] {_name}({shown})")
            return None
        return handler


def _demo_extractor(type_name, data):
    return f"<{type_name}>"


def _read(path: str) -> str:
    with open(path, encoding="utf-8") as f:
        return f.read()


def _render_diagnostic(path: str, source: str, e) -> str:
    """Render a syntax/type error with the offending source line and a caret,
    using the position the lexer/checker attached."""
    message = getattr(e, "message", str(e))
    line = getattr(e, "line", None)
    col = getattr(e, "col", None)
    if not line:
        return f"eidos: {path}: {message}"
    src_lines = source.splitlines()
    src = src_lines[line - 1] if 0 <= line - 1 < len(src_lines) else ""
    gutter = f"{line} | "
    caret = " " * (len(gutter) + max(0, (col or 1) - 1)) + "^"
    return (f"eidos: {path}:{line}:{col}: {message}\n"
            f"  {gutter}{src}\n"
            f"  {caret}")


def _fs_resolver(main_path: str):
    """Resolve `import name` to <dir-of-main>/name.do."""
    base = os.path.dirname(os.path.abspath(main_path))

    def resolve(name: str) -> str:
        return _read(os.path.join(base, f"{name}.do"))

    return resolve


def _load_harness(path: str):
    spec = importlib.util.spec_from_file_location("eidos_harness", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def cmd_check(args) -> int:
    if not args:
        sys.stderr.write("eidos: check requires a file\n")
        return 2
    path = args[0]
    source = _read(path)
    errors = check_source_all(source, resolver=_fs_resolver(path))
    if errors:
        for e in errors:
            sys.stderr.write(_render_diagnostic(path, source, e) + "\n")
        n = len(errors)
        sys.stderr.write(f"eidos: {n} error{'s' if n != 1 else ''}\n")
        return 1
    print(f"ok: {path} type-checks")
    return 0


def cmd_run(args) -> int:
    positional = [a for a in args if not a.startswith("-")]
    if not positional:
        sys.stderr.write("eidos: run requires a file\n")
        return 2
    path = positional[0]

    harness_path = None
    if "--harness" in args:
        i = args.index("--harness")
        if i + 1 < len(args):
            harness_path = args[i + 1]

    if harness_path:
        h = _load_harness(harness_path)
        sources = getattr(h, "sources", {})
        extractor = getattr(h, "extractor", _demo_extractor)
        capabilities = getattr(h, "capabilities", {})
        domains = getattr(h, "domains", None)
    else:
        sources = _DemoSources()
        extractor = _demo_extractor
        capabilities = _DemoCapabilities()
        domains = None

    source = _read(path)
    if "--vm" in args:
        from .bytecode import compile_source, run_bytecode, BytecodeError
        try:
            chunks = compile_source(source, resolver=_fs_resolver(path))
        except (EidosSyntaxError, EidosTypeError) as e:
            sys.stderr.write(_render_diagnostic(path, source, e) + "\n")
            return 1
        except BytecodeError as e:
            sys.stderr.write(f"eidos: bytecode backend: {e}\n")
            return 1
        trace, _env = run_bytecode(
            chunks, sources=sources, extractor=extractor,
            capabilities=capabilities, domains=domains)
        print(f"ran {path} (bytecode VM): {len(trace)} effect(s)")
        return 0
    try:
        result = run_source(
            source, sources=sources, extractor=extractor,
            capabilities=capabilities, domains=domains,
            resolver=_fs_resolver(path),
        )
    except (EidosSyntaxError, EidosTypeError) as e:
        sys.stderr.write(_render_diagnostic(path, source, e) + "\n")
        return 1
    except EidosRuntimeError as e:
        sys.stderr.write(f"eidos: runtime error: {e}\n")
        return 1
    print(f"ran {path}: {len(result.trace)} effect(s)")
    return 0


def cmd_build(args) -> int:
    if not args:
        sys.stderr.write("eidos: build requires a file\n")
        return 2
    path = args[0]
    source = _read(path)
    try:
        py = transpile_source(source, resolver=_fs_resolver(path))
    except (EidosSyntaxError, EidosTypeError) as e:
        sys.stderr.write(_render_diagnostic(path, source, e) + "\n")
        return 1
    out_path = (path.rsplit(".", 1)[0] if "." in path else path) + ".py"
    with open(out_path, "w", encoding="utf-8") as f:
        f.write(py)
    print(f"built {out_path}")
    return 0


def cmd_emit_bytecode(args) -> int:
    """Compile a checked program to portable bytecode JSON on stdout, for the
    native VM: `eidos emit-bytecode app.do | eidos run-bytecode`. Runs with no Python."""
    if not args:
        sys.stderr.write("eidos: emit-bytecode requires a file\n")
        return 2
    path = args[0]
    source = _read(path)
    try:
        from .bytecode import compile_source
        from .bytecode_json import payload
        chunks = compile_source(source, resolver=_fs_resolver(path))
    except (EidosSyntaxError, EidosTypeError) as e:
        sys.stderr.write(_render_diagnostic(path, source, e) + "\n")
        return 1
    print(payload(chunks))
    return 0


def cmd_new(args) -> int:
    if not args:
        sys.stderr.write("eidos: new requires a file path\n")
        return 2
    path = args[0]
    if os.path.exists(path):
        sys.stderr.write(f"eidos: {path} already exists\n")
        return 1
    with open(path, "w", encoding="utf-8") as f:
        f.write(SCAFFOLD)
    print(f"created {path}  (try: eidos check {path})")
    return 0


def main(argv=None) -> int:
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] in ("help", "-h", "--help"):
        print(HELP)
        return 0
    if argv[0] in ("version", "-v", "--version"):
        print(f"eidos {VERSION}")
        return 0
    table = {"check": cmd_check, "run": cmd_run, "build": cmd_build,
             "new": cmd_new, "emit-bytecode": cmd_emit_bytecode}
    handler = table.get(argv[0])
    if handler is None:
        sys.stderr.write(f"eidos: unknown command: {argv[0]}\n")
        print(HELP)
        return 1
    return handler(argv[1:])


def eidoc_main(argv=None) -> int:
    """The compiler entry point. `eidoc <file.do>` type-checks (compiles) a
    program; today that is a static check, and gains codegen at Stage 6."""
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] in ("-h", "--help", "help"):
        print("eidoc <file.do> - type-check (compile-check) an Eidos program")
        return 0
    if argv[0] in ("version", "-v", "--version"):
        print(f"eidoc {VERSION}")
        return 0
    return cmd_check(argv)


if __name__ == "__main__":
    sys.exit(main())
