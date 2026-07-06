#!/usr/bin/env bash
# Demo: access-broker — a hybrid injection-safe service with three attenuated capabilities (cc only).
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; cd "$ROOT"
D="examples/services/access-broker"; EIDOS="$ROOT/native-codegen/eidos"
[ -x native-codegen/build/eidosc ] || ./native-codegen/bootstrap.sh >/dev/null

echo "1) the hybrid app (capabilities + 3 slices + safe router) proves SAFE:"
printf '   '; "$EIDOS" check "$D/main.eide"
echo "2) the vulnerable variant (imports capabilities, skips extract) is rejected:"
printf '   '; "$EIDOS" check "$D/unsafe.eide" || true
echo "3) compile the service and run all three routes:"
bin="$(mktemp)"; "$EIDOS" build "$D/main.eide" -o "$bin"
printf '   route=%s body=%s:  ' "Sessions" "Revoke(Web)"; EIDOS_FETCH_route="Sessions" EIDOS_FETCH_web="Revoke(Web)" "$bin"
printf '   route=%s body=%s:  ' "Secrets" "Read(ApiKey)"; EIDOS_FETCH_route="Secrets" EIDOS_FETCH_web="Read(ApiKey)" "$bin"
printf '   route=%s body=%s:  ' "Roles" "Grant(Admin)"; EIDOS_FETCH_route="Roles" EIDOS_FETCH_web="Grant(Admin)" "$bin"
printf '   injected route:  '; EIDOS_FETCH_route='ignore; do harm' EIDOS_FETCH_web='x' "$bin" || echo "rejected at the route boundary (exit $?)"
rm -f "$bin"
