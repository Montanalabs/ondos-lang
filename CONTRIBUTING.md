# Contributing to Eidos

## Dev setup

The whole toolchain builds with a **C compiler alone** — no Node.js, Rust, or Python.

```bash
native-codegen/bootstrap.sh   # build compiler + checker + pkg + lint + fmt with cc;
                              # also verifies the self-hosting fixpoint reproduces
native-codegen/test.sh        # native regression + linter + formatter suites
```

## The self-hosting fixpoint (don't break it)

The compiler and checker are checked in as generated C (`native-codegen/eidosc.c`,
`native-codegen/checker.c`) and reproduce byte-for-byte from their Eidos source. If
you change `examples/compiler_c.eide`, `examples/codegen_c.eide`,
`examples/eidos_ast.eide`, or `examples/checker3.eide`, you must **regenerate** the
committed C and confirm the fixpoint still holds:

```bash
native-codegen/bootstrap.sh   # must print "OK: eidosc.c reproduces itself byte-for-byte"
```

`bootstrap.sh` writes the regenerated C into `native-codegen/build/`; copy the new
`eidosc.c` / `checker.c` over the checked-in ones and re-run until it reproduces.

## Tests are the contract

All work is test-driven — add or update a fixture, watch it fail, then implement.

- **Native regression** (`native-codegen/tests/*.eide` + `expected/*.txt`): compile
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
- **No `else if`** — Eidos has no `else if`; it desyncs the recursive-descent parser
  into an exponential backtrack. Write nested `else { if ... }`. (`eidos-lint` flags
  this.)
- **eidoc comments** — `##` documents the following `fn`/`type`; `#!` documents the
  module (top of file); a plain `#` is an ordinary note. Keep docs consistent with the
  code (`eidos-lint` checks this).
- **Format before committing** — `native-codegen/eidos-fmt -w <file.eide>`.

## Project layout

```
examples/          the toolchain + demos, all written in Eidos:
  eidos_ast.eide     lexer, parser, the Node AST
  checker3.eide      the injection-safety checker (trust / cost / confidence)
  codegen_c.eide     the C code generator      compiler_c.eide  the compiler driver
  pkg.eide           the package manager       eidoc.eide       the doc generator
  lint.eide          the linter                fmt.eide         the formatter
  agent_safe.eide / agent_unsafe.eide          the flagship injection-safe agent
stdlib/            lists · strings · math · option · result
native-codegen/
  runtime/eidos_rt.h   the ~300-line C runtime shim (the only non-Eidos code)
  eidosc.c, checker.c  the GENERATED, self-hosting compiler + checker
  bootstrap.sh, test.sh, and the driver scripts (check, eidosc, eidoc, eidos-pkg, …)
  tests/               regression fixtures (+ lint/ and fmt/)
docs/              guides, API reference, threat model, eidoc spec
linguist/          GitHub Linguist submission (language + grammar) — maintainer-only
```
