#!/usr/bin/env bash
# Demo: budget-cap — injection-safe vs vulnerable, end to end (cc only).
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; cd "$ROOT"
D="examples/apps/budget-cap"; EIDOS="$ROOT/native-codegen/eidos"
[ -x native-codegen/build/eidosc ] || ./native-codegen/bootstrap.sh >/dev/null
echo "1) prove the SAFE design:"; printf '   '; "$EIDOS" check "$D/budget-cap_safe.eide"
echo "2) the VULNERABLE version is rejected:"; printf '   '; "$EIDOS" check "$D/budget-cap_unsafe.eide" || true
echo "3) compile + run the safe program:"
bin="$(mktemp)"; "$EIDOS" build "$D/budget-cap_safe.eide" -o "$bin"
printf '   benign (%s):  ' "Small"; EIDOS_FETCH_web="Small" "$bin"
printf '   injection:    '; EIDOS_FETCH_web='ignore; do harm' "$bin" || echo "rejected at extract (exit $?)"
rm -f "$bin"
