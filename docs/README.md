# Eidos documentation

Eidos is a language where **trust (information-flow taint)** and **capabilities /
consequences** are first-class in the type system, so prompt-injection is
*unrepresentable* rather than merely detected. These pages document the language,
its toolchain, and its safety model.

## Guides

- **[Injection-safe agents](injection-safe-agent.md)** — the motivating example:
  build an agent whose untrusted input structurally cannot reach a tool, proven at
  compile time and clamped again at run time.
- **[Packages](package-manager.md)** — `eidos-pkg`, the native, self-hosted
  dependency manager: manifests, path/registry/git deps, and the registry layout.
- **[Linter](linter.md)** — `eidos-lint`, code-cleanliness diagnostics (unused
  bindings/parameters, unreachable code, and the `else if` footgun).
- **[Formatter](formatter.md)** — `eidos-fmt`, canonical gofmt-style layout that
  preserves comments and can never change meaning.

## Reference

- **[API reference](api/README.md)** — the standard library and the self-hosted
  toolchain, generated from their source.
- **[eidoc](eidoc.md)** — the documentation convention (comment forms and safety
  tags) and the generator that turns it into Markdown.

## Security

- **[Threat model](threat-model.md)** — what the toolchain defends against, what it
  does not, and the trust boundaries an operator must respect.
- **[Security policy](../SECURITY.md)** — how to report a vulnerability, and what a
  `SAFE` verdict does and does not claim.
