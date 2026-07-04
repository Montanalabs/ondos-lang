# Native backend roadmap — retiring the Rust VM

**Goal:** Eidos programs (and eventually the Eidos toolchain itself) compile to
**standalone native executables**, so the ~2000-line Rust bytecode interpreter is
retired. The end state: the only non-Eidos code is a tiny C runtime shim
(`native-codegen/runtime/eidos_rt.h`, ~100 lines) plus the OS/libc — the same
irreducible floor every compiled language sits on (Go's runtime is Go+asm, Rust's
is Rust+C). Everything above the shim — program logic, compiler, checker, stdlib —
is Eidos.

**Target:** Eidos → **C** → native binary via the system `cc`. Chosen because it
removes *both* Rust and Python in one move, a C compiler is the OS's own native
toolchain (present everywhere, cross-compiles), and it is the classic provable
bootstrapping path. (LLVM/Cranelift are alternatives but add a heavier, non-native
dependency; C keeps the floor minimal. A direct-to-machine-code backend — own
assembler/linker — is a later purism, not required to retire the VM.)

## Phase 0 — prove the target (DONE)

Hand-translate representative programs to C against the runtime shim; compile with
`cc`; confirm the native binary's effect trace is **byte-identical** to the Rust
VM, and that the **runtime `extract` domain-clamp** (the flagship injection
defense) fires natively.

- `native-codegen/runtime/eidos_rt.h` — tagged `Value`, VM-equivalent arithmetic,
  `ei_extract` domain-clamp, and the `{"trace":[["name",[args]]]}` printer.
- `native-codegen/proto/compute.c` — `compute.do` → `{"trace":[["emit",[42]]]}` ✓ identical.
- `native-codegen/proto/agent_safe.c` — benign `fetch` runs; **injection payload
  rejected at `extract` (exit 3)** — the safety property holds in native code ✓.

**Result:** the path works, including defense in depth. The rest is automation.

## Phase 1 — automated generator for the injection-safety subset (DONE)

`examples/codegen_c.do` (in **Eidos**, mirroring `codegen.do`) walks the
`eidos_ast.do` AST and emits C instead of bytecode; driver `examples/compiler_c.do`
does loadSource → lex → parse → `compile_c` → emit C. It runs on the Rust VM
(transitional), and the emitted C is compiled by `cc`.

Covered: `let`, int/str/bool literals, arithmetic (`+`/`-`/`*` incl. precedence &
string-concat), `fetch` (from `$EIDOS_FETCH_<src>`), `extract` (+ auto-emitted
closed-type domain arrays), `quarantined`/`privileged`/`commit`, sink detection
from `grant`s, and effect calls. `native-codegen/diff.sh` differential-tests every
`native-codegen/tests/*.do`: native trace == VM trace (byte-identical), and the
flagship `extract` domain-clamp rejects an injection payload natively (exit 3).
**All green.** Next: Phase 2.

## Phase 2 — full language (IN PROGRESS)

**Phase 2a — functions + control flow (DONE).** Each Eidos `fn f(a,b)` → a C
function `Value f_f(Value v_a, Value v_b)` (prototypes emitted first for mutual
recursion; a trailing `return ei_unit();` covers fall-through). `if`/`while` →
C `if`/`while` guarded by `ei_truthy`; all binary operators including comparisons
(`ei_eq`/`ei_lt`/…) and short-circuit `and`/`or` (mapped to C `&&`/`||`); user-fn
calls in expression *and* statement position; effects inside functions. Differential
harness (`native-codegen/tests/*.do`): **11/11 byte-identical to the VM** — fib,
factorial, while-loop+mutation, mutual recursion, accumulator recursion, nested
`if`, effects-in-functions, plus the flagship injection rejection. The native
path stays gated by `eidos check` (checker3) exactly as the bytecode path.

**Phase 2b — data (DONE).** `Value` grew a heap side (arena-style): lists,
records (field names + values), enums with payloads, and maps (Value keys). Codegen
covers `ListLit`/`IndexAcc`, `RecLit`/`FieldAcc`, enum construction, `map{}`, and
`match` lowered to a tag-dispatch `if/else` chain with `ei_payload` bindings.
Builtins `len`/`append`/`has_key`/`get_or` wired to shim functions; the trace
printer renders lists/records/enum-payloads/maps in the VM's exact JSON. **16/16
differential** incl. a recursive Tree ADT (sum/depth), records, lists, maps, and
compound-value emission. Also fixed a pre-existing `eidos_ast.do` parser bug
(`parse_mul_tail` dropped postfix `.field`/`[idx]` on the right operand of `*`) —
corrected for **both** backends; bootstrap regenerated and re-verified reproducible.

**Phase 2c — the rest (DONE).** First-class **function values** via a uniform ABI:
every fn compiles to `Value f_name(const Value *argv)`, a fn value is `ei_fn(name,
ptr)`, direct calls go to `f_name(...)` and indirect calls through a value go to
`ei_call(...)` — so HOFs (`map`/`reduce`/`twice`) and fn-returning-fn work.
**Module `import` resolution** mirrors the bytecode compiler's `resolve_all`
(transitive loadSource + dedup + flat-merge), so multi-file programs and the
embedded stdlib compile natively. **Builtins**: `len`/`append`/`has_key`/`get_or`/
`keys`/`values` + the string ops (`substring`/`index_of`/`contains`/`starts_with`/
`ends_with`/`to_upper`/`to_lower`/`trim`/`replace`/`split`), dispatched uniformly
to `ei_<name>`. **19/19 differential** incl. HOFs, `import lists` (map/reduce/range
through the stdlib), and all string ops. (Known self-hosted-parser limitations,
pre-existing, worked around in tests: no `else if`, and no immediate call-of-call
`f(x)(y)` — bind to a variable first.)

**Phase 2 is complete: the full language compiles to native code.** Next is
Phase 3 — compiling the compiler itself.

## Phase 3 — self-compile the compiler → drop Rust (DONE)

The Eidos compiler now compiles **itself** to native code. Prerequisite added to
the runtime: real I/O effects — `ei_loadSource` (reads the input + imported modules
from `$EIDOS_INPUT`/`$EIDOS_MODPATH`), a raw-emit mode (`$EIDOS_RAW_EMIT`) so a
compiled compiler prints its C, and a **1 GB-stack thread** (`ei_run_big_stack`)
so the deeply-recursive compiler doesn't overflow the C stack (mirrors the VM).
Also completed the builtin set (`abs`/`min`/`max`/`mod`/`concat`) and fixed
`ei_add`'s string fallback to stringify ints (`"" + 42 == "42"`) — a bug the
self-compile surfaced.

**Bootstrap (`native-codegen/bootstrap.sh`):** the Rust VM compiles
`examples/compiler_c.do` (+ imports) to C **once** -> `cc` -> native `eidosc`.
Thereafter `eidosc` compiles Eidos programs — and **rebuilds itself** — with no
Rust VM and no Python. Verified: the **native self-hosting fixpoint** holds
(`eidosc` recompiles the compiler to byte-identical C), `eidosc` compiles
fib/factorial/tree_adt/HOFs/agent_safe matching the VM, and the flagship injection
is rejected natively at `extract`.

The generated compiler is checked in as **`native-codegen/eidosc.c`** — build it
with just `cc -pthread -I runtime eidosc.c -o eidosc` (no Rust, no Python at all).
Drive it with `native-codegen/eidosc <file.do> -o <out>`.

### Phase 3b — native checker → Rust VM fully retired (DONE)

`eidosc` compiles `examples/checker3.do` (the injection-safety checker) to C →
`cc` → a native `check` binary. Verified: it gives **identical verdicts to the VM
checker across 282 programs** (82 corpus + 200 fuzzed), including the Gate-3 fixes
(input-capability taint, interprocedural confidence). Checked in as
`native-codegen/checker.c` (reproducible); driver `native-codegen/check <file.do>`
(SAFE→exit 0, UNSAFE→exit 1).

**The Rust VM is now fully retired.** The complete injection-safety workflow —
**check, compile, run** — runs as native binaries produced from Eidos source:

```
native-codegen/bootstrap.sh              # build the toolchain with cc only:
native-codegen/check  app.do             #   checker, native  -> SAFE / UNSAFE
native-codegen/eidosc app.do -o app      #   compile to a native executable
./app                                    #   run
```

Both `native-codegen/{eidosc,checker}.c` are checked in, so the whole toolchain
builds from Eidos source with **just `cc`** — no Rust, no Python.

> **Epilogue (removal).** The Rust VM and the Python reference implementation have
> since been **removed** from the repo. The Rust VM had been the one-time seed that
> produced the first `eidosc.c`; because `eidosc.c` is checked in and self-hosting,
> `cc` alone now builds and reproduces the toolchain. The Python side had been a
> development-time differential oracle. Both remain recoverable from git history if
> a re-seed or independent cross-check is ever wanted; this document's earlier
> references to "the Rust VM" describe how the native backend was originally built.

## Phase 4 — packaging + registry (IN PROGRESS)

**Increment 1 (DONE) — path deps + manifest + lockfile.** `eidos-pkg` is a package
manager *written in Eidos and compiled to a native binary* (`examples/pkg.do`). It
reads a manifest (`eidos.pkg`), installs path dependencies into `eidos_modules/`,
and writes a lockfile (`eidos.lock`); `eidosc` auto-resolves `eidos_modules/`. New
native runtime effects underpin it: `readPath`/`writeFile`/`listDir`/`makeDir`/
`fileExists`. Verified end-to-end (install → native `check` → native compile →
run) with no Rust VM and no Python.

**Increment 2 (DONE) — versioned/registry deps + transitive resolution.** A
file-based registry (`$EIDOS_REGISTRY/<name>/<version>/`), caret version selection,
**transitive** deps-of-deps with dedup, and conflict / no-satisfying-version
detection — the semver logic and solver written in Eidos (added the `getEnv`
effect). Verified: a project depending on `statlib 1.0.0` transitively pulls
`mathx 1.2.0` (highest `^1.0.0`), builds, and runs; incompatible-major and
no-match cases are reported as errors.

**Increment 3 (DONE) — git deps + publish (the network layer).** Added a `runCmd`
subprocess effect; `dep <name> git <url> <rev>` clones + checks out + installs
(transitively); `eidos-pkg publish` copies a package into the registry. Verified a
full round-trip: publish `greetlib 2.1.0` → a project depending on `greetlib 2.0.0`
resolves + installs it; a git dep (local repo, pinned SHA) clones + builds + runs.
See [`package-manager.md`](package-manager.md).

**Increment 4 (DONE) — hosted registry over HTTP.** `$EIDOS_REGISTRY` may now be an
`http://…` URL; `eidos-pkg` fetches a package's `index` and version `*.tar.gz`
archives over HTTP (via `curl`/`runCmd`) and extracts them, with the same caret
resolution + transitive install. `publish` writes the HTTP-serveable layout (index
+ tarball), so a published registry directory can be served by any static file
server. Verified live: published two versions, served with a static HTTP server,
and a client resolved `^1.0.0` → `1.2.0` and built against the HTTP-fetched dep.
Remaining: direct remote *publish* (upload endpoint), richer semver, integrity hashes.

---

Earlier framing of this phase (now partly realized):
`eidos` produces native binaries directly (`eidos build app.do -o app`). Then the
package manager + registry (manifest, lockfile, resolver, hosted index) — an
independent product, buildable in parallel.

## Invariant (unchanged across every phase)

Native codegen must preserve THE INVARIANT: tainted data crosses `extract` before
any sink/effect/branch. Safety is proven at compile time by `checker3` (unchanged);
the native runtime keeps the `extract` domain-clamp as defense in depth. Every
phase gates on the differential trace test + the checker's verdict — the same
discipline that got the VM path to zero laundering holes.
