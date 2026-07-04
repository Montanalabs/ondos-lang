# Running Eidos with zero Python

Eidos is self-hosted: its lexer, parser, trust/consequence checker, and compiler
are all written *in Eidos* and run on the native Rust VM. Python is only a
**one-time bootstrap** — it compiled the self-hosted toolchain once, and the
resulting bytecode is checked in. After that, no Python is ever invoked.

## The checked-in bootstrap

`native-vm/bootstrap/` holds the toolchain, pre-compiled to bytecode:

| File | What it is |
|------|-----------|
| `compiler.bc.json` | the self-hosted compiler (`examples/compiler.do`) — lexer + parser + codegen, compiled to VM bytecode |
| `checker3.bc.json` | the self-hosted trust/consequence checker (`examples/checker3.do`) |

### Reproducible, and no longer Python-dependent

The checked-in bytecode is exactly what the `eidos` binary emits when it compiles
the toolchain's own source — it is a self-consistent fixpoint, reproducible by
anyone with the binary and the source:

```
eidos compile examples/compiler.do  > native-vm/bootstrap/compiler.bc.json
eidos compile examples/checker3.do  > native-vm/bootstrap/checker3.bc.json
```

Verify it (byte-for-byte reproduction + recorded checksums):

```
eidos bootstrap --verify        # in-process: recompile embedded source, compare
./scripts/verify-bootstrap.sh   # against the checked-in files + SHA256SUMS
```

Python was only the *original* one-time seed that produced the very first
self-hosted compiler; the core has since been recompiled by itself and no longer
depends on it. (A full diverse-double-compilation audit is future work; the
preview establishes self-consistency and reproducibility.)

## Using it — the self-contained `eidos` binary

The checker and compiler are embedded in the `eidos` binary as bytecode, and the
modules/stdlib they load are embedded too — so a single executable checks,
compiles, and runs Eidos programs with no adjacent files and no Python:

```
(cd native-vm && cargo build --release)     # build once -> target/release/eidos

eidos check   examples/demo.do    # -> SAFE (exit 0) / UNSAFE (exit 1)
eidos compile examples/demo.do    # -> bytecode JSON on stdout
eidos run     examples/compute.do # -> compile then run; prints the effect trace
```

Copy that one binary to an empty directory and it still works — the toolchain
travels inside it.

The general runner `run-bytecode` can execute any compiled document and, with
`--input <file>` / `--srcdir <dir>`, wire the `loadSource` capability so a
*compiler* bytecode can be driven directly (this is how the fixpoint below is
computed):

```
eidos compile examples/compiler.do > gen2.json        # embedded compiler compiles the COMPILER
eidos run-bytecode --input examples/compiler.do --emit gen2.json > gen3.json  # gen2 compiles it again
diff gen2.json gen3.json                               # -> identical
```

`gen2 == gen3`: the self-hosted compiler, compiled by itself, reproduces itself
byte-for-byte. That is the self-hosting fixpoint — and every step above runs on
the Rust VM with zero Python.

## Scope

The self-hosted **checker** (`checker3`) is the authoritative safety gate. It
enforces the injection-safety trust axis (fuzz-validated: 0 laundering holes over
~10⁴ random programs), including through helper functions, blocks, and match arms
(context-sensitive re-analysis of function bodies, in both statement and
expression position), plus the consequence axes (cost / reversibility /
confidence), effect-taxonomy/`allow` policy, and capability attenuation. Taint is
tracked through every construct — `fetch<T>`, `input`-capability reads
(e.g. `readFile`), values returned unconditionally from a function, records/ADTs,
and aliasing — and the confidence floor is likewise propagated across function
returns. Its verdict is differentially checked against an independent Python
reference implementation over the corpus, a red-team battery, and a fuzzer.

### Scope boundary — it is a *safety* checker, not a *type* checker

`checker3` verifies the trust and consequence properties; it does **not** perform
full name-resolution / type-checking. A program that is ill-formed in a way
unrelated to safety — e.g. it references an undefined variable — may be reported
`SAFE` (the value has no taint, and the program would fail to run for an unrelated
reason). This is not a laundering hole: an undefined name carries no tainted
value. Well-formedness (undefined variables, arities, type mismatches) is the job
of the compiler front-end / the Python reference `check_source`, which does both.
The guarantee `checker3` makes is specifically: *no tainted data reaches a sink,
control-flow decision, or trusted position without crossing `extract`, and the
consequence-axis contracts hold* — for programs that are otherwise well-formed.
