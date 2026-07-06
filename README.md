<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/eidos-logo-dark.svg" />
    <img width="64" src="assets/eidos-logo-light.svg" alt="Eidos" />
  </picture>
</p>

<h1 align="center">Eidos</h1>

<p align="center">
  <strong>A language where trust and capabilities are first-class in the type system.</strong><br />
  Prompt-injection is <em>unrepresentable</em> — a structural rejection at compile time, not a heuristic.
</p>

<p align="center">
  <img src="https://img.shields.io/github/v/release/Montanalabs/eidos-lang?color=4A9EAB&label=release" alt="release" />
  <img src="https://img.shields.io/badge/license-Apache--2.0-4A9EAB" alt="license" />
  <img src="https://img.shields.io/badge/built%20with-cc-4A9EAB" alt="built with cc" />
  <img src="https://img.shields.io/badge/by-Montana%20Labs-171717" alt="Montana Labs" />
</p>

## Why it exists

Prompt injection is the defining security failure of AI agents: untrusted content — a
web page, an email, a tool result — carries instructions, and the agent obeys them.
Today that's fought with filters, regexes, and models that *usually* refuse. Eidos
makes it a **type-system property** instead: untrusted data is *tainted*, and tainted
data **cannot** reach a privileged action, drive control flow, or be treated as
trusted unless it first crosses an explicit `extract` boundary into a closed (finite)
type. The vulnerable program does not compile. The flagship application is
**injection-safe AI agents**.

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

Try to `delete(page)` directly and the checker rejects it — the injected instructions
in `page` can never become a `delete` argument. And at run time the compiled binary
re-clamps `extract` output to the closed type, so an injection payload that doesn't
conform is refused at the trust boundary (defense in depth).

## What it enforces

Four **consequence axes**, all statically checked and composable:

- **Trust** — tainted data can't reach a sink, branch a condition, or be trusted without `extract`.
- **Cost** — per-capability costs and a program `budget` (recursion/loops bounded).
- **Reversibility** — irreversible effects require an explicit `commit` block.
- **Confidence** — extracted values carry a certainty floor that sinks can require.

Plus **capabilities**: granted per program, first-class values you can pass around,
attenuated inward with `using`, forbidden en masse with `allow`.

## Install

**macOS, Linux, WSL:**

```bash
curl -fsSL https://montanalabs.ai/eidos-lang/install.sh | bash
```

Fetches the source, builds the toolchain with a C compiler, and puts the umbrella
`eidos` command (plus `check`, `eidosc`, `eidoc`, `eidos-pkg`, `eidos-lint`, `eidos-fmt`)
on your PATH. Only a C compiler is required — **no Node.js, Rust, or Python**. It also
installs the Eidos syntax-highlighting extension into every editor it finds (VS Code,
Cursor, …).

Pin a reproducible [release](https://github.com/Montanalabs/eidos-lang/releases) with
`EIDOS_VERSION` — this also uses **prebuilt binaries** (fast, no build) when an asset
exists for your platform, falling back to building from source otherwise:

```bash
curl -fsSL https://montanalabs.ai/eidos-lang/install.sh | EIDOS_VERSION=latest bash
```

The default (no `EIDOS_VERSION`) tracks `main` and builds from source. Either way,
`eidosc` needs a C compiler to compile *your* programs — Eidos emits C.

> The `montanalabs.ai/eidos-lang/install.sh` URL redirects to the script in this repo.
> If the redirect isn't reachable, install directly from GitHub:
> `curl -fsSL https://raw.githubusercontent.com/Montanalabs/eidos-lang/main/scripts/install.sh | bash`

## Start a project

```bash
eidos new myapp && cd myapp    # scaffolds eidos.toml + an injection-safe main.eide + .gitignore
eidos add mathx 1.2.0          # record a dependency (caret ^1.2.0)
eidos info                     # project metadata (author, license, …) + dependencies
eidos run main.eide            # check (gate on SAFE), compile, and run
eidos serve service/           # serve a multi-module service over HTTP (path → route, body → input)
```

(`eidos init` does the same in the current directory.)

`eidos` is the umbrella CLI over the whole toolchain:

```bash
eidos check app.eide           # prove injection-safe -> SAFE / UNSAFE
eidos build app.eide -o app    # compile to a standalone native executable
eidos fmt  app.eide            # format in place — a file or a whole dir (--check for CI)
eidos lint app.eide            # cleanliness + eidoc doc-consistency
eidos version                  # print the toolchain version
eidos help                     # list all commands
```

Each subcommand is also a standalone binary (`check`, `eidosc`, `eidos-fmt`, …) if you
prefer calling them directly.

## Self-hosted and native

Eidos is **self-hosted**: its lexer, parser, injection-safety checker, compiler,
package manager, linter, and formatter are all written **in Eidos** (`examples/*.eide`).
The compiler emits **C**, so an Eidos program becomes a standalone native executable,
and the whole toolchain builds with a **C compiler alone**. The compiler and checker
are checked in as generated C (`native-codegen/eidosc.c`, `native-codegen/checker.c`)
and are **self-hosting**: `eidosc` recompiles its own Eidos source to a byte-identical
`eidosc.c`. The only non-Eidos code is a ~300-line C runtime shim plus libc.

## Documentation

- **[Example apps](examples/apps)** — runnable injection-safe agents (email, web, calendar, support, code-review), each a safe/vulnerable pair with a demo
- **[Layered services](examples/services)** — complete `routes → handler → service → repository` services (payments, deploys, moderation) proven injection-safe across modules
- **[Injection-safe agents](docs/injection-safe-agent.md)** — the motivating guide
- **[Packages](docs/package-manager.md)** — the `eidos-pkg` dependency manager
- **[Linter](docs/linter.md)** — `eidos-lint` cleanliness + eidoc doc-consistency
- **[Formatter](docs/formatter.md)** — `eidos-fmt` canonical layout
- **[API reference](docs/api/README.md)** — stdlib + toolchain
- **[eidoc](docs/eidoc.md)** — the documentation convention
- **[Threat model](docs/threat-model.md)** — what the toolchain does and does not defend against

## Build & test

```bash
native-codegen/bootstrap.sh   # build with cc (compiler + checker + pkg + lint + fmt), verify the self-hosting fixpoint
native-codegen/test.sh        # native regression + linter + formatter suites
```

## Status

**Preview.** The central safety claim is backed by the checker's design and a native
regression suite — it has **not** been externally audited. Treat a `SAFE` verdict as a
strong engineering claim, not an audited guarantee. See
[docs/threat-model.md](docs/threat-model.md) and [SECURITY.md](SECURITY.md).

## Contributing & security

Contributions welcome — see [CONTRIBUTING.md](CONTRIBUTING.md) and our
[Code of Conduct](CODE_OF_CONDUCT.md). Found a soundness hole or vulnerability? Please
report it privately per our [Security Policy](SECURITY.md) rather than opening a public
issue.

## License

[Apache-2.0](LICENSE) © Montana Labs.
