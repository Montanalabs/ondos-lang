# Eidos threat model

This document states what the `eidos` toolchain defends against, what it does
*not*, and the trust boundaries an operator must respect. It is written for the
**preview** release and will be revised before any "audited" claim is made.

## The one property

> **Tainted data must cross the `extract<ClosedType>` boundary (inside a
> `quarantined` block) before it can reach a sink/effect, drive control flow, or
> be treated as trusted.**

Everything below serves that property. A build that violates it is broken
regardless of any other quality.

## Assets

1. **The safety verdict.** When `eidos check P` prints `SAFE`, program `P` must
   not contain a taint-laundering path. A false `SAFE` (unsafe program accepted)
   is the highest-severity defect.
2. **The runtime confinement.** When a checked program runs, untrusted input must
   remain structurally confined to the declared closed type at each `extract`.
3. **Process integrity.** The tool must not crash, hang, or corrupt state on
   hostile input (malformed source, malformed bytecode, adversarial programs).

## Actors and trust boundaries

| Actor | Trusted? | Boundary |
|-------|----------|----------|
| Program author | partially | May write any program; the checker is the gate. A program is *not* trusted to be safe — it is *proven* safe or rejected. |
| Untrusted runtime input (`fetch`, tool results) | no | Enters as *tainted*; may reach effects only via `extract<ClosedType>`. |
| Bytecode fed to `run-bytecode` | no | Arbitrary/malformed bytecode must never crash the process (only produce a clean error). |
| The toolchain itself (checker/compiler) | yes | Embedded, checksummed, reproducible from source (see `docs/python-free.md`). |

## What the tool defends against

- **Prompt injection / taint laundering (compile time).** The self-hosted checker
  rejects any program where tainted data reaches a sink, a control-flow decision,
  or a trusted position without an `extract`. This is enforced *through* helper
  functions, blocks, and match arms — you cannot launder taint through indirection.
  Fuzz-validated: 0 laundering holes over ~10⁴ generated programs.
- **Injection at the trust boundary (run time).** The compiler emits each closed
  type's domain; the VM re-validates `extract` output against it, so an injection
  payload that does not conform to the closed command set is rejected even at
  run time. Defense in depth.
- **Denial of service via the runtime.** A per-run instruction limit
  (`--max-steps`, default 20 billion) and a wall-clock timeout (`--timeout`,
  default 120 s) bound every execution. A call-depth guard turns unbounded
  recursion into a clean error before it can exhaust the stack.
- **Process crashes on hostile input.** All internal VM faults are trapped and
  reported as structured errors (exit code 3); no Rust panic or backtrace reaches
  the user. Validated by a coverage-guided fuzzer (`cargo fuzz`, targets
  `vm_bytecode` and `check_source`) configured to mirror production panic handling,
  plus a differential CLI fuzzer.

## What the tool does NOT defend against (preview scope)

- **A wrong closed type.** If an author declares `type Cmd = Approve | Deny |
  RunShell`, then `RunShell` is, by definition, an allowed command. The type
  system enforces that only declared commands flow to the sink; it does not judge
  whether the *set* you declared is wise. Choosing the closed type is the author's
  security-critical responsibility.
- **The semantics of trusted effects.** Eidos governs *what data* may reach an
  effect, not what the effect implementation does. A capability wired to a
  dangerous operation is dangerous.
- **Side channels / timing.** No mitigation for timing, cache, or resource
  side channels.
- **Supply-chain of the build.** The preview is reproducible and checksummed but
  **not yet externally audited**; the toolchain's own correctness is asserted by
  its test suite, differential oracle, and fuzzers, not by a third party.
- **Memory-safety of dependencies.** The VM is safe Rust, but its crates
  (`serde_json`, `im`, `indexmap`) are trusted as-is.

## Reporting

Security reports: see `SECURITY.md`. Because this is a preview, treat a `SAFE`
verdict as a strong engineering claim backed by tests and fuzzing — not as an
audited guarantee.
