#!/usr/bin/env bash
# modpath-test.sh — path-based imports: a module in a subdirectory is named by its path
# (import domain.greeter), and a `src/` source root lets imports drop the src prefix.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/src/domain" "$tmp/src/endpoints"
printf 'fn greet() { return "hi" }\n'                                        > "$tmp/src/domain/greeter.wave"
printf 'import domain.greeter\nfn handle() { return greet() }\n'             > "$tmp/src/endpoints/hello.wave"
printf 'grant emit\nimport endpoints.hello\nprivileged { emit(handle()) }\n' > "$tmp/main.wave"

pass=0; fail=0
v="$("$ROOT/native-codegen/check" "$tmp/main.wave" 2>/dev/null || true)"
case "$v" in
  SAFE) pass=$((pass+1)); printf '  ok     %s\n' "path import (import endpoints.hello -> domain/greeter) via src root";;
  *)    fail=$((fail+1)); printf '  FAIL   path import -> %s\n' "$v";;
esac
# a bare name at the src root still resolves (zero-slash path)
printf 'grant emit\nfn f() { return 1 }\n' > "$tmp/src/util.wave"
printf 'grant emit\nimport util\nprivileged { emit(f()) }\n' > "$tmp/m2.wave"
v2="$("$ROOT/native-codegen/check" "$tmp/m2.wave" 2>/dev/null || true)"
case "$v2" in
  SAFE) pass=$((pass+1)); printf '  ok     %s\n' "bare import at src root (zero-slash path)";;
  *)    fail=$((fail+1)); printf '  FAIL   bare src-root import -> %s\n' "$v2";;
esac
echo "== modpath: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
