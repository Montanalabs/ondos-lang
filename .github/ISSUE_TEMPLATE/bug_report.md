---
name: Bug report
about: Report a defect in the Eidos toolchain
title: ''
labels: bug
assignees: ''
---

> **Security issue / soundness hole?** (a program that reaches a sink with tainted data yet is reported `SAFE`) — do NOT file it here. See [SECURITY.md](../../SECURITY.md) for private disclosure.

**Describe the bug**
A clear and concise description of what's wrong.

**Minimal reproducer**
The smallest `.eide` program that shows it, and the exact command:
```eidos
# program here
```
```
$ check app.eide      # or eidosc / eidos-fmt / eidos-lint …
```

**Expected vs. actual**
What you expected (e.g. `SAFE`/`UNSAFE`, formatted output) vs. what happened (include the verdict/output and any error).

**Environment**
- Eidos version / commit (or `EIDOS_VERSION`):
- OS + arch (`uname -sm`):
- C compiler (`cc --version` first line):

**Additional context**
Anything else — the generated C, stack trace, etc.
