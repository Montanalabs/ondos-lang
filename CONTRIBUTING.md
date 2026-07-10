# Contributing to Ondos

## Dev setup

The whole toolchain builds with a **C compiler alone** — no Node.js, Rust, or Python.

```bash
native-codegen/bootstrap.sh   # build compiler + checker + pkg + lint + fmt with cc;
                              # also verifies the self-hosting fixpoint reproduces
native-codegen/test.sh        # native regression + linter + formatter suites
```

## The self-hosting fixpoint (don't break it)

The compiler and checker are checked in as generated C (`native-codegen/ondosc.c`,
`native-codegen/checker.c`) and reproduce byte-for-byte from their Ondos source. If
you change `examples/compiler_c.wave`, `examples/codegen_c.wave`,
`examples/ondos_ast.wave`, or `examples/checker3.wave`, you must **regenerate** the
committed C and confirm the fixpoint still holds:

```bash
native-codegen/bootstrap.sh   # must print "OK: ondosc.c reproduces itself byte-for-byte"
```

`bootstrap.sh` writes the regenerated C into `native-codegen/build/`; copy the new
`ondosc.c` / `checker.c` over the checked-in ones and re-run until it reproduces.

## Tests are the contract

All work is test-driven — add or update a fixture, watch it fail, then implement.

- **Native regression** (`native-codegen/tests/*.wave` + `expected/*.txt`): compile
  and run each program, compare output.
- **Linter** (`native-codegen/tests/lint/`): each fixture's diagnostics.
- **Formatter** (`native-codegen/tests/fmt/`): each fixture formats to its expected
  output, and formatting is idempotent across the codebase.

Keep `native-codegen/bootstrap.sh` and `native-codegen/test.sh` green before opening a
PR. CI runs exactly these.

## Conventions

- **THE INVARIANT** — tainted data must cross the `extract<ClosedType>` boundary
  (inside `quarantined`) before it can reach a sink/effect, drive control flow, or be
  treated as trusted. Letting tainted data through as trusted is the one unacceptable
  bug; a checker change that opens a laundering path is a soundness hole.
- **No `else if`** — Ondos has no `else if`; it desyncs the recursive-descent parser
  into an exponential backtrack. Write nested `else { if ... }`. (`ondos-lint` flags
  this.)
- **ondoc comments** — `##` documents the following `fn`/`type`; `#!` documents the
  module (top of file); a plain `#` is an ordinary note. Keep docs consistent with the
  code (`ondos-lint` checks this).
- **Format before committing** — `native-codegen/ondos-fmt -w <file.wave>`.

## Project layout

```
examples/          the toolchain + demos, all written in Ondos:
  ondos_ast.wave     lexer, parser, the Node AST
  checker3.wave      the injection-safety checker (trust / cost / confidence)
  codegen_c.wave     the C code generator      compiler_c.wave  the compiler driver
  pkg.wave           the package manager       ondoc.wave       the doc generator
  lint.wave          the linter                fmt.wave         the formatter
  agent_safe.wave / agent_unsafe.wave          the flagship injection-safe agent
stdlib/            lists · strings · math · option · result
native-codegen/
  runtime/ondos_rt.h   the ~300-line C runtime shim (the only non-Ondos code)
  ondosc.c, checker.c  the GENERATED, self-hosting compiler + checker
  bootstrap.sh, test.sh, and the driver scripts (check, ondosc, ondoc, ondos-pkg, …)
  tests/               regression fixtures (+ lint/ and fmt/)
docs/              guides, API reference, threat model, ondoc spec
linguist/          GitHub Linguist submission (language + grammar) — maintainer-only
```
