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

echo "[4/4] smoke test: eidosc compiles + runs a program, no VM"
./native-codegen/eidosc examples/compute.do -o "$OUT/compute"
out="$("$OUT/compute")"
[ "$out" = '{"trace":[["emit",[42]]]}' ] && echo "      OK: $out" || { echo "      FAIL: $out" >&2; exit 1; }

echo "done. Native toolchain at $OUT/eidosc — build programs with native-codegen/eidosc <file.do> -o <out>"
