# The Ondos formatter

`ondos-fmt` rewrites Ondos source into one canonical layout — gofmt for `.wave`.
Like the rest of the toolchain it is an Ondos program (`examples/fmt.wave`) compiled
to a native binary, built with `cc` alone.

```sh
ondos fmt app.wave            # format IN PLACE (a file or a whole directory)
ondos fmt --stdout app.wave   # print the formatted source instead of writing
ondos fmt --check src/        # list files that aren't formatted, exit 1 (CI / pre-commit)
```

Writing in place is the default (like `rustfmt`). A directory is expanded to its
`*.wave` files recursively.

## What it does

- **2-space indentation**, one level per brace depth; no tabs.
- **One statement per line.** Multiple statements crammed on a line are split;
  blocks expand across lines.
- **Canonical spacing:** single spaces around binary operators and `=`/`=>`, a space
  after each comma, no space inside `(`/`[` or before `)`/`]`, tight `.field`,
  tight `fetch<T>` / `extract<T>` generics.
- **Blank lines:** exactly one blank line separates every top-level `fn` (so
  functions are consistently spaced no matter how the source spaced them);
  elsewhere the source's own blank lines are kept, with runs collapsed to one.
- **Every comment is preserved** — module headers (`#!`), item docs (`##`), and
  inline notes (`#`), in place.

A trivial block — a single simple statement, no nested block, no interior comment —
is kept inline; everything else expands:

```ondos
fn square(x) { return x * x }          # single statement -> inline

fn choose(x) {                         # nested control flow -> expanded
  if x == 0 {
    return 1
  } else {
    log(x)
    return f(x - 1)
  }
}
```

## Why it is safe

The formatter never rebuilds syntax from an AST (which would risk changing meaning).
It reuses the trusted front-end (`ondos_ast`) only to find token **boundaries**, then
**re-emits the original tokens** with new whitespace — so by construction it can only
change spacing, never the tokens themselves. As a belt-and-suspenders check, the
driver re-tokenizes its own output and compares both the code-token sequence and the
comment set against the input; on any mismatch it emits the **input unchanged**. So a
formatting bug degrades to a no-op, never to corrupted code.

This is verified in the strongest possible way: reformatting the compiler's own
source (`checker3.wave`, ~1300 lines) still compiles to a **byte-identical** binary,
and formatting is **idempotent** across every source in the repo — both checked by
`native-codegen/fmt-test.sh`.

## Limitations

- No line-wrapping: a long expression stays on its (long) line; the formatter changes
  whitespace between tokens but never breaks an expression across lines.
- If a file uses a construct the recognizer does not model, the safety guard makes the
  whole file a no-op rather than partially formatting it.
