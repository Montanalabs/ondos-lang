# The Ondos linter

`ondos-lint` reports **code-cleanliness** issues — the kind a compiler tolerates but
a careful author would not. It is distinct from `check`, which proves
*injection-safety*: the linter never comments on trust or capabilities, only on
tidiness. Like the rest of the toolchain it is an Ondos program (`examples/lint.wave`)
compiled to a native binary, built with `cc` alone.

```sh
native-codegen/ondos-lint app.wave     # prints diagnostics; exit 0 = clean, 1 = issues
```

## What it checks

| Check | Example | Message |
|-------|---------|---------|
| **`else if`** (unsupported) | `} else if x { … }` | `L<line>: else-if is not supported — write ``else { if ... }`` ` |
| **Unused binding** | `let x = 5` never referenced | `` fn f: unused binding `x` `` |
| **Unused parameter** | `fn g(y) { return 1 }` | `` fn g: unused parameter `y` `` |
| **Unreachable code** | a statement after `return` | `` fn h: unreachable code after `return` `` |

### Doc consistency (ondoc)

These fire **only when a `##` doc block exists** — the linter never requires a
function to be documented, it only checks that the docs that *are* written agree
with the code:

| Check | Message |
|-------|---------|
| `@param` names a non-parameter | `` L<n>: fn f — @param `bogus` is not a parameter `` |
| a parameter is undocumented while others are documented | `` L<n>: fn f — parameter `y` is undocumented (others are) `` |
| the same parameter is documented twice | `` L<n>: fn f — duplicate @param `x` `` |
| `@pure` alongside `@effect`/`@requires` | `L<n>: fn f — @pure contradicts @effect/@requires` |
| documented `@param` order differs from the signature | `L<n>: fn f — @param order differs from the signature` |

A function with no doc block, or a doc block with only a summary and no `@param`, is
never flagged. This is a *consistency* check, not a coverage requirement.

`else if` is special: Ondos has no such form, and feeding it to the parser triggers
an exponential backtrack. The linter catches it with a **token scan before parsing**,
so you get a clear one-line diagnostic (with a line number) instead of a hang. Write
nested blocks instead:

```ondos
if a > 0 {
  ...
} else {
  if a < 0 { ... } else { ... }
}
```

## How it works

The linter reuses the trusted front-end (`ondos_ast`) rather than duplicating it. A
linter-local, line-tracking lexer produces `{kind, value, line}` tokens that the
pristine `parse_program` consumes unchanged (it reads only `kind`/`value`), so the
token scan gets line numbers while the parser stays untouched. The remaining checks
are walks over the `Node` AST:

- **references** — every `VarRef` (plus call names and assignment targets, counted
  conservatively as uses) in a scope;
- **bindings** — names introduced by `let` and by function parameters;
- a binding is reported only when it appears in **zero** references, so there are no
  false positives.

## Diagnostics and exit code

Each issue is one line. The driver exits `1` if any issue is found and `0` when the
file is clean, so `ondos-lint` slots into a pre-commit hook or CI check.

The regression suite lives in `native-codegen/tests/lint/` and runs via
`native-codegen/lint-test.sh`.

## Limitations

- Diagnostics for the AST checks are keyed by enclosing function, not by line number
  (the shared AST does not carry source positions). Only the `else if` check reports
  a line. Precise line numbers for every diagnostic would require threading positions
  through the parser.
- Variable **shadowing** and unused **match-arm bindings** are not yet reported.
- The linter analyses one file's own definitions; it does not follow `import`s.
