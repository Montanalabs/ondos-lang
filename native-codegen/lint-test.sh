#!/usr/bin/env bash
# Linter regression: run eidos-lint over each tests/lint/*.eide and compare its
# output to tests/lint/expected/<name>.txt.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
BIN="native-codegen/build/eidos-lint"
[ -x "$BIN" ] || { echo "run native-codegen/bootstrap.sh first" >&2; exit 1; }
pass=0; fail=0
for f in native-codegen/tests/lint/*.eide; do
  n="$(basename "$f" .eide)"; exp="native-codegen/tests/lint/expected/$n.txt"
  got="$(EIDOS_INPUT="$f" EIDOS_RAW_EMIT=1 "$BIN" 2>/dev/null || true)"
  want="$(cat "$exp" 2>/dev/null)"
  if [ "$got" = "$want" ]; then pass=$((pass+1)); printf '  ok   %s\n' "$n"
  else fail=$((fail+1)); printf '  FAIL %s\n       want: %s\n       got:  %s\n' "$n" "$want" "$got"; fi
done
echo "== lint: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
