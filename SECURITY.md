# Security policy

## Status: preview — not externally audited

Eidos is a **preview**. Its central safety claim — that a program which passes
`check` cannot launder untrusted (tainted) data to a sink, control-flow decision,
or trusted position without crossing an `extract<ClosedType>` boundary — is backed
by the checker's design and a native regression suite. It has **not** been reviewed
by an independent third party. Treat `SAFE` as a strong engineering claim, not an
audited guarantee.

See [`docs/threat-model.md`](docs/threat-model.md) for the full model of what is
and is not defended.

## Reporting a vulnerability

Please report suspected vulnerabilities **privately**. Do not open a public issue
for a security problem.

- Email: **info@montanalabs.ai** with subject `eidos security`.
- Include: the program or input, the observed behavior, and the expected behavior.

The highest-severity class is a **soundness hole**: a program that launders tainted
data to an effect/sink/branch yet is reported `SAFE`. A minimal `.eide` reproducer
plus the `native-codegen/check` output is ideal.

We aim to acknowledge reports within a few business days.

## Reproducibility of the trusted core

The checker and compiler are checked in as generated C (`native-codegen/checker.c`,
`native-codegen/eidosc.c`) and are **self-hosting**: `native-codegen/bootstrap.sh`
builds the compiler with `cc`, then confirms it recompiles its own Eidos source to
a byte-identical `eidosc.c` and reproduces the checked-in `checker.c`. So the
trusted core is not an opaque blob — it reproduces from Eidos source.

## Hardening in place

- **Defense in depth.** Injection safety is proven at compile time by the checker
  *and* re-enforced at run time: the compiled binary clamps every `extract` output
  to its closed-type domain, refusing untrusted input that does not conform.
- **Deep recursion.** The compiler runs its own logic on a large-stack thread so a
  deeply-recursive program does not overflow the C stack.

## Known limitations (preview)

- The safety claim rests on the checker plus a regression suite, **not** on an
  independent second implementation or an external audit.
- The native runtime does not currently impose per-program instruction/time limits;
  an untrusted *compiled* program runs under normal OS limits.
