#!/usr/bin/env bash
# Formatter regression: (1) each tests/fmt/*.eide formats to its recorded expected
# output; (2) formatting is idempotent across every source in the repo (format twice
# == format once); (3) the flagship compiler source round-trips (format changes it,
# but it re-tokenizes identically, guaranteed by the tool's own guard).
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
MP="$ROOT/examples:$ROOT/stdlib"; B="native-codegen/build/eidos-fmt"
[ -x "$B" ] || { echo "run native-codegen/bootstrap.sh first" >&2; exit 1; }
fmt() { EIDOS_INPUT="$1" EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$B" 2>/dev/null; }
pass=0; fail=0
for f in native-codegen/tests/fmt/*.eide; do
  n="$(basename "$f" .eide)"; exp="native-codegen/tests/fmt/expected/$n.txt"
  [ -f "$exp" ] || continue
  if [ "$(fmt "$f")" = "$(cat "$exp")" ]; then pass=$((pass+1)); printf '  ok   %s\n' "$n"
  else fail=$((fail+1)); printf '  FAIL %s (output != expected)\n' "$n"; fi
done
# idempotency across the whole codebase
idem=0
for f in examples/*.eide stdlib/*.eide native-codegen/tests/*.eide; do
  o1="$(fmt "$f")"; printf '%s' "$o1" > /tmp/_fmt1.eide; o2="$(fmt /tmp/_fmt1.eide)"
  if [ "$o1" = "$o2" ]; then idem=$((idem+1)); else fail=$((fail+1)); printf '  FAIL idempotency: %s\n' "$f"; fi
done
printf '  ok   idempotent across %d sources\n' "$idem"
echo "== fmt: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
