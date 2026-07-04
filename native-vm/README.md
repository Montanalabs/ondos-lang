# eidos — the native toolchain binary

`eidos` is the self-contained, **zero-Python** Eidos toolchain: a single Rust
binary that **checks**, **compiles**, and **runs** Eidos programs. The self-hosted
checker and compiler are embedded as (reproducible) bytecode, and the modules and
stdlib they load are embedded too — so the binary works with no adjacent files.

## Build

```bash
cargo build --release        # → target/release/eidos
```

## Use

```bash
eidos check   app.do              # SAFE (exit 0) / UNSAFE (exit 1)
eidos compile app.do              # bytecode JSON on stdout
eidos run     app.do              # compile + run; prints the effect trace
eidos run-bytecode prog.bc.json   # run compiled bytecode (or from stdin)
eidos bootstrap --verify          # re-derive the embedded toolchain from source
eidos --version | --help
```

Exit codes: `0` ok/SAFE · `1` UNSAFE · `2` usage error · `3` runtime error.
Resource limits: `--max-steps N`, `--timeout SECS` (both bound every run).

`run-bytecode` accepts a JSON document (stdin or a path):

```json
{ "chunks":  { "<fn>": {"instrs": [[op, ...], ...], "params": [...]}, ... },
  "sources": { "<name>": <value> },     // optional, for fetch
  "inputs":  { "<cap>":  <value> },     // optional, return value for input caps
  "domains": { "<Type>": ["A", "B"] } } // optional, closed-type domains for extract
```

and prints the effect trace: `{ "trace": [ ["emit", ["SAFE"]] ] }`. With
`--input <file>` / `--srcdir <dir>` it wires a `loadSource` capability so a
compiler bytecode can be driven directly (used to compute the self-hosting
fixpoint).

## Guarantees

- **Injection safety.** `eidos check` runs the self-hosted checker (`examples/checker3.do`)
  — the authoritative trust/consequence gate. Its verdict is differentially
  validated against an independent Python reference over corpora, a red-team
  battery, and fuzzers (0 taint-laundering holes over ~10⁴ well-typed programs).
- **Runtime defense in depth.** The compiler emits each closed type's domain and
  the VM re-validates every `extract` against it.
- **Reproducible core.** The embedded checker/compiler bytecode is exactly what
  this binary emits when it compiles its own source; verify with `eidos bootstrap --verify`.
- **Panic-free.** Every internal fault, malformed input, resource-limit hit, or
  recursion overflow is reported as a clean error (exit 3) — validated by
  `cargo fuzz` (targets `vm_bytecode`, `check_source`) and integration tests.

## Equivalence testing

The VM mirrors `eidos/bytecode.py`'s stack machine op-for-op and is
differential-tested against it in `tests/test_native_vm.py`: for every program,
the Python VM and this binary must produce an identical trace — including the
self-hosted toolchain running natively.

## Preview status

This is a **preview** and has not been externally audited. See the top-level
`SECURITY.md` and `docs/threat-model.md`.
