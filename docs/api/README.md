# API reference

Generated from ondoc comments by `native-codegen/ondoc` (see [../ondoc.md](../ondoc.md)).
Regenerate with `native-codegen/ondoc <file.wave> > docs/api/<name>.md`.

## Standard library

- [stdlib/lists](lists.md) — higher-order list operations
- [stdlib/strings](strings.md) — string helpers
- [stdlib/math](math.md) — integer math
- [stdlib/option](option.md) — `Some(v)` / `None`
- [stdlib/result](result.md) — `Ok(v)` / `Err(e)`

## Toolchain (self-hosted, in Ondos)

- [examples/ondos_ast](ondos_ast.md) — lexer, parser, and the `Node` AST
- [examples/checker3](checker3.md) — the injection-safety checker (trust / cost / confidence)
- [examples/codegen_c](codegen_c.md) — the C code generator
- [examples/compiler_c](compiler_c.md) — the compiler driver
- [examples/pkg](pkg.md) — the package manager (`ondos-pkg`)
- [examples/ondoc](ondoc.md) — the documentation generator (this tool)
- [examples/lint](lint.md) — the linter (`ondos-lint`)
- [examples/fmt](fmt.md) — the formatter (`ondos-fmt`)
