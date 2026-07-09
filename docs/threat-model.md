# Ondos threat model

What the Ondos toolchain defends against, what it does *not*, and the trust
boundaries an operator must respect. Written for the **preview** — it will be
revised before any "audited" claim.

## The one property

> **Tainted data must cross the `extract<ClosedType>` boundary (inside a
> `quarantined` block) before it can reach a sink/effect, drive control flow, or
> be treated as trusted.**

Everything below serves that property. A build that violates it is broken
regardless of any other quality.

## Assets

1. **The safety verdict.** When `check P` prints `SAFE`, program `P` must not
   contain a taint-laundering path. A false `SAFE` (unsafe program accepted) is the
   highest-severity defect.
2. **The runtime confinement.** When a checked program runs, untrusted input must
   remain structurally confined to the declared closed type at each `extract`.
3. **The trusted core.** The checker and compiler are checked in as generated C and
   reproduce from Ondos source (self-hosting fixpoint, verified by
   `native-codegen/bootstrap.sh`) — not an opaque blob.

## Actors and trust boundaries

| Actor | Trusted? | Boundary |
|-------|----------|----------|
| Program author | partially | May write any program; the checker is the gate. A program is *proven* safe or rejected — never trusted to be safe. |
| Untrusted runtime input (`fetch`, tool results, `input` reads) | no | Enters as *tainted*; may reach effects only via `extract<ClosedType>`. |
| The toolchain itself (checker/compiler) | yes | Written in Ondos, compiled to C, self-hosting and reproducible from source. |

## What the tool defends against

- **Prompt injection / taint laundering (compile time).** The checker rejects any
  program where tainted data reaches a sink, a control-flow decision, or a trusted
  position without an `extract` — enforced *through* helper functions, blocks, and
  match arms, so you cannot launder taint through indirection.
- **Injection at the trust boundary (run time).** The compiler emits each closed
  type's domain; the compiled native binary re-validates every `extract` output
  against it, so an injection payload that does not conform is refused at run time.
  **Defense in depth**: proven at compile time, clamped again at run time.

## What the tool does NOT defend against (preview scope)

- **A wrong closed type.** If an author declares `type Cmd = Approve | RunShell`,
  then `RunShell` is, by definition, an allowed command. The type system enforces
  that only declared commands flow to the sink; choosing the *set* is the author's
  security-critical responsibility.
- **The semantics of trusted effects.** Ondos governs *what data* may reach an
  effect, not what the effect does. A capability wired to a dangerous operation is
  dangerous.
- **Independent assurance.** The safety claim rests on the checker's design and a
  regression suite — including an adversarial **red-team corpus** of laundering
  attempts (`native-codegen/tests/redteam/`) that must all be caught — but **not** on
  a second independent implementation, external audit, or coverage-guided fuzzing.
- **Indirect calls through first-class function values are conservatively rejected
  (a precision limit, not a soundness hole).** The taint analysis resolves calls by
  name. A function stored in / passed as a value and invoked indirectly (`let f =
  getit; f()`, `let g = f; g()`, or a higher-order `apply(getit)` that calls its
  parameter) is not name-resolvable, so the checker treats every such call as *both*
  tainted-returning *and* an unverifiable effect — i.e. it reports **UNSAFE**. This
  closes the former laundering gap (a light points-to over the program's function
  values, `smap.fvars`), at the cost of rejecting *benign* higher-order calls too.
  Ondos programs are expected to call by name; route data, not behavior, through
  values. (The laundering attempts are asserted UNSAFE in `tests/redteam/attacks/`
  — `fnval_*` — and the named-call equivalent stays SAFE.)
- **Runtime resource limits.** A *compiled* program runs under normal OS limits;
  the runtime does not impose per-program instruction/time caps.
- **Side channels, and the C runtime shim + libc.** No timing/side-channel
  mitigation; the ~300-line C runtime and libc are trusted as-is.

## Reporting

See `SECURITY.md`. Treat a `SAFE` verdict as a strong engineering claim backed by
the checker and tests — not an audited guarantee.
