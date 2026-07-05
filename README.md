# Eidos

**A language where trust and capabilities are first-class in the type system — so prompt-injection is *unrepresentable*, not merely detected.**

Eidos is a general-purpose language whose differentiator is that **information-flow taint** and **capabilities/consequences** are part of the type system. Untrusted data (`fetch<web>`, a file read, a tool result) is *tainted*, and the checker makes it **impossible** for tainted data to reach a privileged action, drive control flow, or be treated as trusted — unless it first crosses an explicit `extract` boundary into a closed (finite) type. The flagship application is **injection-safe AI agents**.

It's a hard, structural rejection at compile time — never a heuristic.

## Install

```bash
curl -fsSL https://raw.githubusercontent.com/Montanalabs/eidos-lang/main/scripts/install.sh | bash
```

Fetches the source, builds the toolchain with a C compiler, and puts `check`,
`eidosc`, `eidoc`, `eidos-pkg`, `eidos-lint`, and `eidos-fmt` on your PATH. Only a C
compiler is required (no Node.js, Rust, or Python). Editor support: [`editors/vscode`](editors/vscode)
adds Eidos syntax highlighting to VS Code / Cursor.

The one-liner tracks `main`. Pin a reproducible [release](https://github.com/Montanalabs/eidos-lang/releases)
by prefixing `EIDOS_VERSION`:

```bash
curl -fsSL https://raw.githubusercontent.com/Montanalabs/eidos-lang/main/scripts/install.sh | EIDOS_VERSION=v0.1.0 bash
```

## Self-hosted and native

Eidos is **self-hosted**: its lexer, parser, injection-safety checker, compiler, and package manager are all written **in Eidos** (`examples/*.eide`). The compiler emits **C**, so an Eidos program becomes a standalone native executable. The whole toolchain builds with a **C compiler alone** — no other language runtime.

```bash
native-codegen/bootstrap.sh                    # build the toolchain with cc

native-codegen/check   app.eide                  # prove injection-safe -> SAFE / UNSAFE
native-codegen/eidosc  app.eide -o app           # compile to a native executable
./app                                          # run
native-codegen/eidos-pkg [install|publish]     # dependency manager
```

The compiler and checker are checked in as generated C (`native-codegen/eidosc.c`,
`native-codegen/checker.c`) and are **self-hosting**: `eidosc` recompiles its own
Eidos source to a byte-identical `eidosc.c`. The only non-Eidos code is a ~300-line
C runtime shim (`native-codegen/runtime/eidos_rt.h`) plus libc.

## The idea in 20 seconds

```eidos
grant delete
type FileId = Home | Trash | Temp

let page = fetch<web>              # UNTRUSTED data — tainted
quarantined {                      # the only place tainted -> trusted, and only
  let id = extract<FileId>(page)   # into a CLOSED type (a finite value set)
}
privileged {                       # holds capabilities; may never touch tainted data
  delete(id)                       # OK: `id` is trusted and clamped to a FileId
}
```

Try to `delete(page)` directly and the checker rejects it — the injected
instructions in `page` can never become a `delete` argument. And at run time the
compiled binary re-clamps `extract` output to the closed type, so an injection
payload that doesn't conform is refused at the trust boundary (defense in depth).

## What it enforces

Four **consequence axes**, all statically checked and composable:

- **Trust** — tainted data can't reach a sink, branch a condition, or be trusted without `extract`.
- **Cost** — per-capability costs and a program `budget` (recursion/loops bounded).
- **Reversibility** — irreversible effects require an explicit `commit` block.
- **Confidence** — extracted values carry a certainty floor that sinks can require.

Plus **capabilities**: granted per program, first-class values you can pass around,
attenuated inward with `using`, forbidden en masse with `allow`. Taint is tracked
through functions, records/ADTs, aliasing, and `input`-capability reads; the
confidence floor is propagated across function returns.

## Packages

`eidos-pkg` (written in Eidos) resolves **path**, **versioned/registry**, and **git**
dependencies with caret semver and transitive resolution, into `eidos_modules/` +
an `eidos.lock`. A registry is a directory or an `http://…` URL. See
[`docs/package-manager.md`](docs/package-manager.md).

## Documentation

Full docs are in [`docs/`](docs/):

- [Injection-safe agents](docs/injection-safe-agent.md) — the motivating guide
- [Packages](docs/package-manager.md) — the `eidos-pkg` dependency manager
- [Linter](docs/linter.md) — `eidos-lint` code-cleanliness diagnostics
- [Formatter](docs/formatter.md) — `eidos-fmt` canonical gofmt-style layout
- [API reference](docs/api/README.md) — stdlib + toolchain
- [eidoc](docs/eidoc.md) — the documentation convention
- [Threat model](docs/threat-model.md) — what the toolchain does and does not defend against

## Build & test

```bash
native-codegen/bootstrap.sh   # build with cc (compiler + checker + package manager)
native-codegen/test.sh        # native regression
```

## License

Apache-2.0 © Montana Labs.
