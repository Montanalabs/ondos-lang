## What & why

Briefly describe the change and the motivation. Link any related issue (`Closes #123`).

## Type of change

- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Docs / chore

## Checklist

- [ ] `native-codegen/bootstrap.sh` passes — including **`OK: ondosc.c reproduces itself byte-for-byte`** (I regenerated the committed C if I touched the compiler/checker sources)
- [ ] `native-codegen/test.sh` is green (native regression + linter + formatter)
- [ ] I preserved **THE INVARIANT** — no path lets tainted data reach a sink/branch/trusted position without crossing `extract` (no soundness hole)
- [ ] Sources are formatted (`native-codegen/ondos-fmt -w`) and lint-clean (`native-codegen/ondos-lint`)
- [ ] Docs updated if behavior, flags, or the language changed; `CHANGELOG.md` noted for user-facing changes

## Notes for reviewers

Anything reviewers should focus on, trade-offs, or follow-ups.
