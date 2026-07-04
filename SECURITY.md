# Security policy

## Status: preview — not externally audited

The `eidos` toolchain is a **preview release**. Its central safety claim — that a
program which passes `eidos check` cannot launder untrusted (tainted) data to a
sink, control-flow decision, or trusted position without crossing an
`extract<ClosedType>` boundary — is backed by an extensive test suite, a
differential oracle (a second, independent checker implementation), and
coverage-guided fuzzing. It has **not** been reviewed by an independent third
party. Treat `SAFE` as a strong engineering claim, not an audited guarantee.

See [`docs/threat-model.md`](docs/threat-model.md) for the full model of what is
and is not defended.

## Supported versions

During preview, only the latest tagged release receives fixes.

| Version | Supported |
|---------|-----------|
| latest `v0.x` preview | ✅ |
| older previews | ❌ |

## Reporting a vulnerability

Please report suspected vulnerabilities **privately**. Do not open a public issue
for a security problem.

- Email: **info@montanalabs.ai** with subject `eidos security`.
- Include: the program or input, the observed behavior, and the expected behavior.

The highest-severity class is a **soundness hole**: a program that launders
tainted data to an effect/sink/branch yet is reported `SAFE`. If you have such a
case, a minimal `.do` reproducer plus the `eidos check` output is ideal.

We aim to acknowledge reports within a few business days.

## Verifying your download

Every release ships per-artifact `.sha256` files and an aggregated `SHA256SUMS`.
Verify before use:

```sh
# Linux/macOS
shasum -a 256 -c eidos-<platform>.tar.gz.sha256
```

The embedded toolchain bytecode is reproducible from source and can be
re-verified with:

```sh
eidos bootstrap --verify        # recompiles the embedded toolchain and compares
./scripts/verify-bootstrap.sh   # same check against the checked-in bootstrap
```

## Hardening already in place

- **Panic-free VM.** All internal faults are trapped and returned as clean errors
  (exit 3); no crash or backtrace reaches the user. Fuzzed with `cargo fuzz`
  (targets `vm_bytecode`, `check_source`) under production-equivalent panic
  handling, plus a differential CLI fuzzer.
- **Resource limits.** Per-run instruction cap (`--max-steps`), wall-clock timeout
  (`--timeout`), and a call-depth guard against unbounded recursion.
- **Defense in depth.** Compile-time proof *and* a runtime domain-clamp at every
  `extract`.
