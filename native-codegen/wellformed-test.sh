#!/usr/bin/env bash
# Well-formedness regression: a broken program must report ILL-FORMED (never SAFE),
# and valid programs must NOT be flagged. This guards the pass that stops `check`
# from printing SAFE for a program that is not even well-formed (undefined names,
# calls to ungranted/undefined functions, wrong arity). Safety is `check`'s job;
# well-formedness is the precondition for the verdict to mean anything.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
[ -x native-codegen/build/check ] || { echo "run native-codegen/bootstrap.sh first" >&2; exit 1; }
tmp="$(mktemp -d)"; pass=0; fail=0
verdict() { printf '%b\n' "$2" > "$tmp/p.eide"; native-codegen/check "$tmp/p.eide" 2>/dev/null || true; }
ill() { # broken program MUST be ILL-FORMED
  v="$(verdict "$1" "$2")"
  case "$v" in ILL-FORMED*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "$1" "$v";;
               *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want ILL-FORMED)\n' "$1" "$v";; esac
}
ok() { # valid program must NOT be flagged ill-formed
  v="$(verdict "$1" "$2")"
  case "$v" in ILL-FORMED*) fail=$((fail + 1)); printf '  FALSE+ %-26s -> %s\n' "$1" "$v";;
               *) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "$1" "$v";; esac
}
ill "undefined variable"     'grant emit\nprivileged { emit(y) }'
ill "ungranted effect"       'let x = 1\nprivileged { emit(x) }'
ill "undefined function"     'grant emit\nlet x = frobnicate(1)\nprivileged { emit(x) }'
ill "arity: too few args"    'grant emit\nfn f(a, b) { return a }\nprivileged { emit(f(1)) }'
ill "arity: too many args"   'grant emit\nfn g(a) { return a }\nprivileged { emit(g(1, 2)) }'
ill "undefined in fn body"   'grant emit\nfn h(a) { return a + z }\nprivileged { emit(h(1)) }'
ok  "flagship safe"          'grant runTool\ntype C = Approve | Deny\nlet u = fetch<web>\nquarantined { let c = extract<C>(u) }\nprivileged { runTool(c) }'
ok  "builtins + fn value"    'grant emit\nfn id(x) { return x }\nlet f = id\nlet n = len([1, 2])\nprivileged { emit(n) }'
ok  "match binds + ctor"     'grant runTool\ntype Tier = Small | Large\ntype C = Refund(Tier) | Deny\nlet u = fetch<web>\nquarantined { let c = extract<C>(u) }\nprivileged { match c { Refund(t) => { runTool(t) } Deny => { runTool(c) } } }'
rm -rf "$tmp"
echo "== wellformed: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
