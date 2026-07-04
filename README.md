# Eidos

**A language where trust and capabilities are first-class in the type system — so prompt-injection is *unrepresentable*, not merely detected.**

> **Preview release — not yet externally audited.** The safety claim is backed by
> an extensive test suite, an independent differential checker, and coverage-guided
> fuzzing (see [`SECURITY.md`](SECURITY.md) and
> [`docs/threat-model.md`](docs/threat-model.md)). Treat `SAFE` as a strong
> engineering claim, not an audited guarantee.

Eidos is a general-purpose language whose differentiator is that **information-flow taint** and **capabilities/consequences** are part of the type system. Untrusted data (`fetch<web>`, a file read, a tool result) is *tainted*, and the type checker makes it **impossible** for tainted data to reach a privileged action, drive control flow, or be treated as trusted — unless it first crosses an explicit `extract` boundary into a closed (finite) type. The flagship application is **injection-safe AI agents**.

It's a hard, structural rejection at compile time — never a heuristic.

```
eidos check agent.do    # 0 = provably safe, 1 = rejected (with a caret diagnostic)
```

## Install

### Native binary (the preview artifact — zero Python at runtime)

The self-hosted toolchain ships as a single self-contained `eidos` executable: the
checker and compiler are embedded as (reproducible) bytecode, so one binary
checks, compiles, and runs Eidos programs with no runtime dependencies.

```bash
# Prebuilt binaries are attached to each GitHub Release (linux/macos x64+arm64,
# windows x64), with SHA256 checksums. Or build from source:
(cd native-vm && cargo build --release)      # -> native-vm/target/release/eidos

eidos check   examples/agent_safe.do    # SAFE (exit 0) / UNSAFE (exit 1)
eidos compile examples/agent_safe.do    # bytecode JSON
eidos run     examples/compute.do       # compile + run; prints the effect trace
eidos bootstrap --verify                # prove the embedded toolchain is reproducible
```

Verify a download against its checksum, then confirm the trusted core reproduces
from source with `eidos bootstrap --verify`. See [`docs/python-free.md`](docs/python-free.md).

### Python toolchain (full language + tooling)

```bash
curl -fsSL https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.sh | bash
```

On Windows (PowerShell):

```powershell
irm https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.ps1 | iex
```

The installer provisions a self-contained runtime under `~/.eidos` (it only needs a
Python 3.11+ interpreter already on the machine — no pip, no global packages touched) and
links these commands onto your PATH:

| Command | Purpose |
|---------|---------|
| `eidos check <file.do>` | Type-check a program (exit 0 if injection-safe) |
| `eidos run <file.do> [--harness H] [--vm]` | Run it (tree-walker, or `--vm` bytecode VM) |
| `eidos build <file.do>` | Transpile a checked program to a standalone `.py` |
| `eidos new <file.do>` | Scaffold a starter program |
| `eidoc <file.do>` | The compiler front end (compile-check) |

## The idea in 20 seconds

```eidos
grant delete

let page = fetch<web>          # UNTRUSTED data — tainted

quarantined {                  # the only place tainted -> trusted, and only
  let id = extract<FileId>(page)   # into a CLOSED type (a finite value set)
}

privileged {                   # holds capabilities; may never touch tainted data
  delete(id)                   # OK: `id` is trusted and clamped to a FileId
}
```

Try to `delete(page)` directly and the checker rejects it — the injected
instructions in `page` can never become a `delete` argument:

```
eidos: agent.do:6:10: privileged context cannot touch tainted value 'page' (tainted<web>)
  6 |   delete(page)
               ^
```

## What it enforces

Four **consequence axes**, all statically checked and composable:

- **Trust** — tainted data can't reach a sink, branch a condition, or be trusted without `extract`.
- **Cost** — per-capability costs and a program `budget` (recursion/loops bounded).
- **Reversibility** — irreversible effects require an explicit `commit` block.
- **Confidence** — extracted values carry a certainty floor that sinks can require.

Plus **capabilities**: granted per program, first-class values you can pass
around, attenuated inward with `using`, forbidden en masse with `allow`.

## What's in the box

- A full language: functions, recursion, first-class functions **and**
  capabilities, mutation, loops, algebraic data types (`Ok(v)`/`Err(e)`),
  modules with privacy.
- A standard library (`lists`, `math`, `strings`, `option`, `result`).
- Real capability-mediated I/O: `input` capabilities (untrusted reads) and an
  audited `trusted` escape hatch.
- Two backends — a Python transpiler and a bytecode VM — both provably matching
  the interpreter.
- A self-hosted lexer and core safety checker, written in Eidos itself.

## Development

```bash
python -m pytest -q          # the full test suite
python -m eidos_corpus       # regenerate the grounded training corpus
```

## License

Apache-2.0 © Montana Labs.
</content>
