#!/usr/bin/env bash
# Build the native Eidos toolchain with `cc` only — no Rust, no Python.
#
# The compiler is checked in as C (native-codegen/eidosc.c) and is self-hosting:
# once `cc` builds it, `eidosc` recompiles its own Eidos source (examples/
# compiler_c.ei + imports) to a byte-identical eidosc.c. It then compiles the
# checker (checker3.ei) and the package manager (pkg.ei) to native binaries too.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
RT="native-codegen/runtime"; OUT="native-codegen/build"; MP="$ROOT/examples:$ROOT/stdlib"
mkdir -p "$OUT"

echo "[1/5] cc builds the native compiler from eidosc.c"
cc -O2 -pthread -I "$RT" native-codegen/eidosc.c -o "$OUT/eidosc"

echo "[2/5] self-hosting fixpoint: eidosc recompiles its own source"
EIDOS_INPUT=examples/compiler_c.ei EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/eidosc2.c"
if diff -q native-codegen/eidosc.c "$OUT/eidosc2.c" >/dev/null; then echo "      OK: eidosc.c reproduces itself byte-for-byte"
else echo "      FAIL: fixpoint broken (eidosc.c != regenerated)" >&2; exit 1; fi

echo "[3/5] eidosc compiles the checker (checker3.ei) -> native 'check'"
EIDOS_INPUT=examples/checker3.ei EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/checker.c"
cc -O2 -pthread -I "$RT" "$OUT/checker.c" -o "$OUT/check"
if diff -q "$OUT/checker.c" native-codegen/checker.c >/dev/null; then echo "      OK: checker.c reproduces the checked-in source"
else echo "      note: checker.c differs from the checked-in copy (sources changed?)"; fi

echo "[4/5] eidosc compiles the package manager + doc generator -> native binaries"
EIDOS_INPUT=examples/pkg.ei EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/pkg.c"
cc -O2 -pthread -I "$RT" "$OUT/pkg.c" -o "$OUT/eidos-pkg"
EIDOS_INPUT=examples/eidoc.ei EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/eidoc.c"
cc -O2 -pthread -I "$RT" "$OUT/eidoc.c" -o "$OUT/eidoc"

echo "[5/5] smoke: native check + compile + run"
safe="$(EIDOS_INPUT=examples/agent_safe.ei EIDOS_RAW_EMIT=1 "$OUT/check")"
unsafe="$(EIDOS_INPUT=examples/agent_unsafe.ei EIDOS_RAW_EMIT=1 "$OUT/check")"
[ "$safe" = SAFE ] && [ "$unsafe" = UNSAFE ] || { echo "      FAIL: safe=$safe unsafe=$unsafe" >&2; exit 1; }
./native-codegen/eidosc examples/compute.ei -o "$OUT/compute"
out="$("$OUT/compute")"
[ "$out" = '{"trace":[["emit",[42]]]}' ] || { echo "      FAIL: compute=$out" >&2; exit 1; }
echo "      OK: agent_safe=SAFE agent_unsafe=UNSAFE compute=$out"

echo "done — native toolchain built with cc only (no Rust, no Python):"
echo "  native-codegen/check  <file.ei>          # SAFE/UNSAFE"
echo "  native-codegen/eidosc <file.ei> -o <out> # compile to a native executable"
echo "  native-codegen/eidos-pkg [install|publish]"
echo "  native-codegen/eidoc  <file.ei>          # extract eidoc docs -> Markdown"
