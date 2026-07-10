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
verdict() { printf '%b\n' "$2" > "$tmp/p.wave"; native-codegen/check "$tmp/p.wave" 2>/dev/null || true; }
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
# --- type errors: operations the runtime would fault on ---
ill "arithmetic on string"   'grant emit\nlet s = "hi"\nprivileged { emit(s - 1) }'
ill "arithmetic on bool"     'grant emit\nlet b = 1 > 0\nprivileged { emit(b * 2) }'
ill "mixed-type comparison"  'grant emit\nlet s = "a"\nif s > 3 { emit(1) } else { emit(0) }'
ill "call a scalar"          'grant emit\nlet x = 5\nprivileged { emit(x()) }'
ill "index a scalar"         'grant emit\nlet x = 5\nprivileged { emit(x[0]) }'
ok  "string concat with +"   'grant emit\nprivileged { emit("id-" + 5) }'
ok  "int arithmetic"         'grant emit\nlet a = 3\nlet b = a * 2 - 1\nprivileged { emit(b) }'
ok  "same-name diff scopes"  'grant emit\nfn a(x) { return x - 1 }\nfn b(x) { let x2 = "s"\n  return x2 }\nlet r = a(5)\nprivileged { emit(r) }'
ill "arithmetic on list"     'grant emit\nlet xs = [1, 2]\nprivileged { emit(xs - 1) }'
ill "call a container"       'grant emit\nlet r = { a : 1 }\nprivileged { emit(r()) }'
ill "index a record"         'grant emit\nlet r = { a : 1 }\nprivileged { emit(r[0]) }'
ill "record missing field"   'grant emit\nlet r = { a : 1, b : 2 }\nprivileged { emit(r.c) }'
ill "builtin ret misuse"     'grant emit\nlet s = trim("x ")\nprivileged { emit(s - 1) }'
ill "list element type"      'grant emit\nlet xs = ["a", "b"]\nprivileged { emit(xs[0] - 1) }'
ok  "index a list"           'grant emit\nlet xs = [1, 2]\nprivileged { emit(xs[0]) }'
ok  "record good field"      'grant emit\nlet r = { a : 1, b : 2 }\nprivileged { emit(r.a) }'
ok  "len result is int"      'grant emit\nlet xs = [1]\nlet n = len(xs)\nprivileged { emit(n - 1) }'
ill "fn returns str misused"  'grant emit\nfn g() { return "hi" }\nlet r = g()\nprivileged { emit(r - 1) }'
ill "fn returns list; call it" 'grant emit\nfn g() { return [1, 2] }\nlet r = g()\nprivileged { emit(r()) }'
ill "narrow list elem via let" 'grant emit\nlet xs = ["a", "b"]\nlet x = xs[0]\nprivileged { emit(x - 1) }'
ill "narrow rec field via let" 'grant emit\nlet r = { a : "s" }\nlet x = r.a\nprivileged { emit(x - 1) }'
ok  "fn returns int"           'grant emit\nfn g() { return 5 }\nlet r = g()\nprivileged { emit(r - 1) }'
ok  "fn mixed returns"         'grant emit\nfn g(b) { if b > 0 { return 1 } else { return "s" } }\nprivileged { emit(g(1)) }'
ok  "narrow int elem"          'grant emit\nlet xs = [1, 2]\nlet x = xs[0]\nprivileged { emit(x - 1) }'
perr() { # malformed source MUST be a PARSE ERROR (never SAFE/UNSAFE/hang)
  v="$(verdict "$1" "$2")"
  case "$v" in "PARSE ERROR:"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "$1" "$v";;
               *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want PARSE ERROR)\n' "$1" "$v";; esac
}
perr "missing brace"         'grant emit\nif 1 > 0 { emit(1)'
perr "garbage tokens"        'grant emit\n@@@ !!!'
perr "unterminated string"   'grant emit\nlet x = "abc\nprivileged { emit(x) }'
perr "unmatched close"       'grant emit\n} }'
perr "invalid character"     'grant emit\nlet x = 1\nprivileged { emit(x) }\n&'
ill "non-exhaustive match"    'grant emit\ntype C = A | B | D\nlet u = fetch<web>\nquarantined { let c = extract<C>(u) }\nprivileged { match c { A => { emit(1) } B => { emit(2) } } }'
perr "parse error has a line"   'grant emit\nlet a = 1\nlet b = a & 2'
ok  "exhaustive match"         'grant emit\ntype C = A | B | D\nlet u = fetch<web>\nquarantined { let c = extract<C>(u) }\nprivileged { match c { A => { emit(1) } B => { emit(2) } D => { emit(3) } } }'
ok  "match with wildcard"      'grant emit\ntype C = A | B | D\nlet u = fetch<web>\nquarantined { let c = extract<C>(u) }\nprivileged { match c { A => { emit(1) } _ => { emit(0) } } }'
# undefined-name/function diagnostics carry a precise source line
v="$(verdict "located undefined name" 'grant emit\nlet a = 1\nprivileged { emit(zzz) }')"
case "$v" in "ILL-FORMED: line 3: undefined name"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "located undefined name" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want line 3)\n' "located undefined name" "$v";; esac
v="$(verdict "comment name not matched" '# zzz in a comment\ngrant emit\nprivileged { emit(zzz) }')"
case "$v" in "ILL-FORMED: line 3:"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "comment name skipped" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want line 3)\n' "comment name skipped" "$v";; esac
# per-node positions: arity + exhaustiveness diagnostics carry a line
v="$(verdict "arity has a line" 'grant emit\nfn f(a, b) { return a }\nprivileged { emit(f(1)) }')"
case "$v" in "ILL-FORMED: line 3: wrong number"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "arity line" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want line 3)\n' "arity line" "$v";; esac
v="$(verdict "exhaustiveness line" 'grant emit\ntype C = A | B | D\nlet u = fetch<web>\nquarantined { let c = extract<C>(u) }\nprivileged { match c { A => { emit(1) } } }')"
case "$v" in "ILL-FORMED: line 5: non-exhaustive"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "exhaustiveness line" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want line 5)\n' "exhaustiveness line" "$v";; esac
# decimals: valid decimal division is SAFE; misuse is ILL-FORMED
v="$(verdict "decimal division ok" 'grant emit\nlet p = 10.00\nlet q = 4.00\nprivileged { emit(p / q) }')"
case "$v" in SAFE) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "decimal division ok" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want SAFE)\n' "decimal division ok" "$v";; esac
v="$(verdict "int division rejected" 'grant emit\nprivileged { emit(5 / 2) }')"
case "$v" in "ILL-FORMED: line "*"division '/' needs decimals"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "int division rejected" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want division needs decimals)\n' "int division rejected" "$v";; esac
v="$(verdict "dec/int division rejected" 'grant emit\nlet p = 10.5\nprivileged { emit(p / 3) }')"
case "$v" in "ILL-FORMED: line "*"division '/' needs decimals"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "dec by int rejected" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want division needs decimals)\n' "dec by int rejected" "$v";; esac
v="$(verdict "mixing int and decimal" 'grant emit\nlet p = 10.5\nprivileged { emit(p * 3) }')"
case "$v" in "ILL-FORMED: line "*"arithmetic '*' mixes"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "int/dec mix rejected" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want mixes)\n' "int/dec mix rejected" "$v";; esac
# type errors now carry a source line (positioned diagnostics for the LSP)
v="$(verdict "type error has a line" 'grant emit\nlet s = "hi"\nprivileged { emit(s - 1) }')"
case "$v" in "ILL-FORMED: line 3: type error: arithmetic"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "type error line" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want line 3)\n' "type error line" "$v";; esac
v="$(verdict "field error has a line" 'grant emit\nlet r = { a : 1 }\nprivileged { emit(r.zz) }')"
case "$v" in "ILL-FORMED: line 3: type error: record has no field"*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "field error line" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want line 3)\n' "field error line" "$v";; esac
# UNSAFE now carries the leak-site line (sink call / tainted branch)
v="$(verdict "located unsafe sink" 'grant runTool\nlet u = fetch<web>\nprivileged { runTool(u) }')"
case "$v" in "UNSAFE: line 3: "*) pass=$((pass + 1)); printf '  ok     %-26s -> %s\n' "unsafe sink line" "$v";;
             *) fail=$((fail + 1)); printf '  FAIL   %-26s -> %s (want UNSAFE line 3)\n' "unsafe sink line" "$v";; esac
rm -rf "$tmp"
echo "== wellformed: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
