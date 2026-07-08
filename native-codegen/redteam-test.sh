#!/usr/bin/env bash
# Red-team regression: adversarial programs that try to launder tainted data past the
# checker. Every program in tests/redteam/attacks/ MUST prove UNSAFE — a SAFE verdict is a
# soundness HOLE (the one unacceptable bug: tainted data reaching a sink as trusted). Every
# program in tests/redteam/safe/ MUST prove SAFE — an UNSAFE verdict is a false positive.
# This is the evidence the guarantee holds against real evasion, not just the happy path.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
[ -x "native-codegen/build/check" ] || { echo "run native-codegen/bootstrap.sh first" >&2; exit 1; }
pass=0; fail=0
for f in native-codegen/tests/redteam/attacks/*.eide; do
  v="$(native-codegen/check "$f" 2>/dev/null || true)"
  case "$v" in UNSAFE|"UNSAFE: "*) pass=$((pass + 1));; *) fail=$((fail + 1)); printf '  HOLE   %-24s proved %s (must be UNSAFE)\n' "$(basename "$f" .eide)" "$v";; esac
done
for f in native-codegen/tests/redteam/safe/*.eide; do
  v="$(native-codegen/check "$f" 2>/dev/null || true)"
  if [ "$v" = SAFE ]; then pass=$((pass + 1)); else fail=$((fail + 1)); printf '  FALSE+ %-24s proved %s (must be SAFE)\n' "$(basename "$f" .eide)" "$v"; fi
done
echo "== redteam: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
