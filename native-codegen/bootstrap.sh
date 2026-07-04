#!/usr/bin/env bash
# Bootstrap the NATIVE Eidos compiler `eidosc` and retire the Rust VM.
#
# The Rust VM is used exactly ONCE, to compile the Eidos-written Eidos->C compiler
# (examples/compiler_c.do + its imports) to C. That C is compiled by `cc` into the
# native `eidosc`. From then on `eidosc` compiles Eidos programs — and rebuilds
# itself — with no Rust VM and no Python. We prove that by checking the native
# self-hosting fixpoint: eidosc must recompile the compiler to a byte-identical C.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
E="native-vm/target/release/eidos"; RT="native-codegen/runtime"
OUT="native-codegen/build"; MP="$ROOT/examples:$ROOT/eidos/stdlib"
mkdir -p "$OUT"
[ -x "$E" ] || (cd native-vm && cargo build --release)

echo "[1/4] Rust VM compiles the Eidos->C compiler ONCE -> $OUT/eidosc.c"
"$E" compile examples/compiler_c.do > "$OUT/compiler_c.bc.json"
"$E" run-bytecode --timeout 600 --input examples/compiler_c.do \
     --srcdir examples --srcdir eidos/stdlib --emit "$OUT/compiler_c.bc.json" > "$OUT/eidosc.c"

echo "[2/4] cc eidosc.c -> native eidosc (the Rust VM's job is now done)"
cc -O2 -pthread -I "$RT" "$OUT/eidosc.c" -o "$OUT/eidosc"

echo "[3/4] native self-hosting fixpoint: eidosc recompiles the compiler"
EIDOS_INPUT=examples/compiler_c.do EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/eidosc2.c"
if diff -q "$OUT/eidosc.c" "$OUT/eidosc2.c" >/dev/null; then
  echo "      OK: eidosc reproduces itself byte-for-byte."
else
  echo "      FAIL: fixpoint broken (eidosc.c != eidosc2.c)" >&2; exit 1
fi

echo "[4/6] smoke test: eidosc compiles + runs a program, no VM"
./native-codegen/eidosc examples/compute.do -o "$OUT/compute"
out="$("$OUT/compute")"
[ "$out" = '{"trace":[["emit",[42]]]}' ] && echo "      OK: $out" || { echo "      FAIL: $out" >&2; exit 1; }

echo "[5/6] eidosc compiles the CHECKER (checker3.do) -> native 'check' (no VM)"
EIDOS_INPUT=examples/checker3.do EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/checker.c"
cc -O2 -pthread -I "$RT" "$OUT/checker.c" -o "$OUT/check"
# reproducible against the checked-in native-codegen/checker.c
if diff -q "$OUT/checker.c" native-codegen/checker.c >/dev/null; then echo "      OK: checker.c reproduces the checked-in source"; else
  echo "      note: checker.c differs from the checked-in copy (sources changed?)"; fi

echo "[6/6] native checker verdicts match the VM checker"
safe="$(EIDOS_INPUT=examples/agent_safe.do EIDOS_RAW_EMIT=1 "$OUT/check")"
unsafe="$(EIDOS_INPUT=examples/agent_unsafe.do EIDOS_RAW_EMIT=1 "$OUT/check")"
[ "$safe" = SAFE ] && [ "$unsafe" = UNSAFE ] && echo "      OK: agent_safe=SAFE agent_unsafe=UNSAFE" || { echo "      FAIL: safe=$safe unsafe=$unsafe" >&2; exit 1; }

echo "[+] eidosc compiles the package manager (pkg.do) -> native eidos-pkg"
EIDOS_INPUT=examples/pkg.do EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/pkg.c"
cc -O2 -pthread -I "$RT" "$OUT/pkg.c" -o "$OUT/eidos-pkg"

echo "done — fully native toolchain (no Rust VM, no Python) at $OUT/:"
echo "  native-codegen/eidos-pkg                 # install deps (eidos.pkg -> eidos_modules/ + eidos.lock)"
echo "  native-codegen/check  <file.do>          # SAFE/UNSAFE (checker3, native)"
echo "  native-codegen/eidosc <file.do> -o <out> # compile to a native executable"
