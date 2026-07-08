#!/usr/bin/env bash
# modpath-test.sh — a module in a subdirectory resolves by `import <name>` just like a
# top-level one (recursive EIDOS_MODPATH search). Guards the folder-layout feature.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/src/domain" "$tmp/src/endpoints"
printf 'fn greet() { return "hi" }\n'                              > "$tmp/src/domain/greeter.eide"
printf 'import greeter\nfn handle() { return greet() }\n'          > "$tmp/src/endpoints/hello.eide"
printf 'grant emit\nimport hello\nprivileged { emit(handle()) }\n' > "$tmp/main.eide"

pass=0; fail=0
v="$("$ROOT/native-codegen/check" "$tmp/main.eide" 2>/dev/null || true)"
case "$v" in
  SAFE) pass=$((pass+1)); printf '  ok     %s\n' "nested + transitive subdir import resolves";;
  *)    fail=$((fail+1)); printf '  FAIL   nested subdir import -> %s\n' "$v";;
esac
echo "== modpath: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
