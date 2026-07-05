# Changelog

All notable changes to Eidos are recorded here. Versions follow
[semantic versioning](https://semver.org). Eidos is a **preview** — the language
and toolchain may change before 1.0.

## v0.1.0 — preview

First tagged preview of the self-hosted, cc-only Eidos toolchain.

### Language
- Trust (information-flow taint), capabilities, and consequences (cost,
  reversibility, confidence) are first-class in the type system: tainted data
  cannot reach a sink, drive control flow, or be treated as trusted without
  crossing an `extract<ClosedType>` boundary inside `quarantined`.
- Algebraic data types, records, maps, lists, first-class functions, pattern
  matching, and the trust/consequence blocks (`quarantined`, `privileged`,
  `commit`, `using`, `allow`, `budget`, `grant`).

### Toolchain (all written in Eidos, built with a C compiler alone)
- **`check`** — proves a program injection-safe (SAFE / UNSAFE).
- **`eidosc`** — compiles Eidos to C, then to a standalone native executable.
- **`eidos-pkg`** — native package manager: path / registry / git deps, caret
  semver, transitive resolution, a file-based or HTTP registry.
- **`eidoc`** — documentation generator for the eidoc comment convention.
- **`eidos-lint`** — code-cleanliness + eidoc doc-consistency diagnostics.
- **`eidos-fmt`** — canonical, gofmt-style formatter (surface-preserving).
- Self-hosting: the checked-in `eidosc.c` / `checker.c` reproduce byte-for-byte
  from Eidos source (`native-codegen/bootstrap.sh`).

### Distribution
- One-line installer (`scripts/install.sh`): builds from source with `cc`, wraps
  the drivers onto `PATH`, and installs the VS Code / Cursor syntax-highlighting
  extension. Pin a release with `EIDOS_VERSION`.

### Not included (preview scope)
- No external audit or second independent implementation; treat a `SAFE` verdict
  as a strong engineering claim, not an audited guarantee. See
  [`docs/threat-model.md`](docs/threat-model.md).
