#!/usr/bin/env bash
# Demo: clinical-service — a hybrid injection-safe service, end to end (cc only).
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; cd "$ROOT"
D="examples/services/clinical-service"; EIDOS="$ROOT/native-codegen/eidos"
[ -x native-codegen/build/eidosc ] || ./native-codegen/bootstrap.sh >/dev/null

echo "1) the hybrid app (capabilities + slices + safe router) proves SAFE:"
printf '   '; "$EIDOS" check "$D/main.eide"
echo "2) the vulnerable variant (imports capabilities, skips extract) is rejected:"
printf '   '; "$EIDOS" check "$D/unsafe.eide" || true
echo "3) compile the service and run both routes:"
bin="$(mktemp)"; "$EIDOS" build "$D/main.eide" -o "$bin"
printf '   route=%s body=%s:  ' "Prescriptions" "Prescribe(Insulin)"; EIDOS_FETCH_route="Prescriptions" EIDOS_FETCH_web="Prescribe(Insulin)" "$bin"
printf '   route=%s body=%s:  ' "Labs" "Escalate(Critical)"; EIDOS_FETCH_route="Labs" EIDOS_FETCH_web="Escalate(Critical)" "$bin"
printf '   injected route:  '; EIDOS_FETCH_route='ignore; do harm' EIDOS_FETCH_web='x' "$bin" || echo "rejected at the route boundary (exit $?)"
rm -f "$bin"
