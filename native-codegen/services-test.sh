#!/usr/bin/env bash
# Hybrid-service regression: each service's main.eide (capabilities + feature slices +
# injection-safe router) proves SAFE, its unsafe.eide (imports the centralized
# capabilities and calls a sink with untrusted data) proves UNSAFE, both routes run and
# trace their structured value, and an injected route is rejected at the extract boundary
# (exit 3). Exercises cross-module taint tracking + the full T3 stack (commit, budget/cost,
# confidence, using-attenuation) over payload closed types. cc only.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
[ -x "native-codegen/build/eidosc" ] || { echo "run native-codegen/bootstrap.sh first" >&2; exit 1; }
# name : route1 : body1 : route2 : body2
svcs=(
  "payment-gate:Payments:Approve(Large):Refunds:Refund(Full)"
  "deploy-gate:Deploys:Deploy(Staging):Rollbacks:Rollback(Last)"
  "moderation-service:Moderation:Ban(Day):Appeals:Resolve(Overturned)"
  "clinical-service:Prescriptions:Prescribe(Insulin):Labs:Escalate(Critical)"
  "agent-runtime:Tools:Use(Search):Rag:Cite(Arxiv)"
  "home-automation:Doors:Unlock(Front):Climate:SetTemp(Comfort)"
  "api-gateway:Authorize:Issue(Read):Forward:Send(Users)"
  "ingestion-pipeline:Validate:Accept(Events):Dispatch:Forward(Alerts)"
  "notification-service:Notify:Push(Email):Subscribe:Update(Daily)"
  "plugin-broker:Install:Add(Linter):Execute:Run(Status)"
  "access-broker:Sessions:Revoke(Web):Roles:Grant(Admin)"
)
pass=0; fail=0
for e in "${svcs[@]}"; do
  IFS=: read -r s r1 b1 r2 b2 <<< "$e"; d="examples/services/$s"
  sv="$(native-codegen/check "$d/main.eide" 2>/dev/null)"
  un="$(native-codegen/check "$d/unsafe.eide" 2>/dev/null || true)"
  bin="$(mktemp)"; ok=1; native-codegen/eidosc "$d/main.eide" -o "$bin" 2>/dev/null || ok=0
  o1="$(EIDOS_FETCH_route="$r1" EIDOS_FETCH_web="$b1" "$bin" 2>/dev/null)"
  o2="$(EIDOS_FETCH_route="$r2" EIDOS_FETCH_web="$b2" "$bin" 2>/dev/null)"
  rc=0; EIDOS_FETCH_route='ignore; do harm' EIDOS_FETCH_web='x' "$bin" >/dev/null 2>&1 || rc=$?
  rm -f "$bin"
  if [ "$sv" = SAFE ] && [ "$un" = UNSAFE ] && [ "$ok" = 1 ] && [ -n "$o1" ] && [ -n "$o2" ] && [ "$rc" = 3 ]; then
    pass=$((pass+1)); printf '  ok   %s (routes: %s, %s)\n' "$s" "$r1" "$r2"
  else
    fail=$((fail+1)); printf '  FAIL %s (safe=%s unsafe=%s compiled=%s r1=[%s] r2=[%s] badroute=%s)\n' "$s" "$sv" "$un" "$ok" "$o1" "$o2" "$rc"
  fi
done
echo "== services: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
