#!/usr/bin/env bash
# Build the native Eidos toolchain with `cc` only — no Rust, no Python.
#
# The compiler is checked in as C (native-codegen/eidosc.c) and is self-hosting:
# once `cc` builds it, `eidosc` recompiles its own Eidos source (examples/
# compiler_c.eide + imports) to a byte-identical eidosc.c. It then compiles the
# checker (checker3.eide) and the package manager (pkg.eide) to native binaries too.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
RT="native-codegen/runtime"; OUT="native-codegen/build"; MP="$ROOT/examples:$ROOT/stdlib"
CC="${CC:-cc}"   # override to cross/universal-build, e.g. CC="cc -arch arm64 -arch x86_64"
mkdir -p "$OUT"

echo "[1/5] cc builds the native compiler from eidosc.c"
$CC -O2 -pthread -I "$RT" native-codegen/eidosc.c -o "$OUT/eidosc"

echo "[2/5] self-hosting fixpoint: eidosc recompiles its own source"
EIDOS_INPUT=examples/compiler_c.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/eidosc2.c"
if diff -q native-codegen/eidosc.c "$OUT/eidosc2.c" >/dev/null; then echo "      OK: eidosc.c reproduces itself byte-for-byte"
else echo "      FAIL: fixpoint broken (eidosc.c != regenerated)" >&2; exit 1; fi

echo "[3/5] eidosc compiles the checker (checker3.eide) -> native 'check'"
EIDOS_INPUT=examples/checker3.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/checker.c"
$CC -O2 -pthread -I "$RT" "$OUT/checker.c" -o "$OUT/check"
if diff -q "$OUT/checker.c" native-codegen/checker.c >/dev/null; then echo "      OK: checker.c reproduces the checked-in source"
else echo "      note: checker.c differs from the checked-in copy (sources changed?)"; fi

echo "[4/5] eidosc compiles the package manager + doc generator + linter -> native binaries"
EIDOS_INPUT=examples/pkg.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/pkg.c"
$CC -O2 -pthread -I "$RT" "$OUT/pkg.c" -o "$OUT/eidos-pkg"
EIDOS_INPUT=examples/eidoc.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/eidoc.c"
$CC -O2 -pthread -I "$RT" "$OUT/eidoc.c" -o "$OUT/eidoc"
EIDOS_INPUT=examples/lint.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/lint.c"
$CC -O2 -pthread -I "$RT" "$OUT/lint.c" -o "$OUT/eidos-lint"
EIDOS_INPUT=examples/fmt.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/fmt.c"
$CC -O2 -pthread -I "$RT" "$OUT/fmt.c" -o "$OUT/eidos-fmt"
EIDOS_INPUT=examples/info.eide EIDOS_MODPATH="$MP" EIDOS_RAW_EMIT=1 "$OUT/eidosc" > "$OUT/info.c"
$CC -O2 -pthread -I "$RT" "$OUT/info.c" -o "$OUT/eidos-info"
# the LSP server is hand-written C (it shells out to `check`); no runtime/eidosc needed
$CC -O2 -o "$OUT/eidos-lsp" native-codegen/eidos_lsp.c

echo "[5/5] smoke: native check + compile + run"
safe="$(EIDOS_INPUT=examples/agent_safe.eide EIDOS_RAW_EMIT=1 "$OUT/check")"
unsafe="$(EIDOS_INPUT=examples/agent_unsafe.eide EIDOS_RAW_EMIT=1 "$OUT/check")"
case "$unsafe" in UNSAFE|"UNSAFE: "*) unsafe_ok=1;; *) unsafe_ok=0;; esac
[ "$safe" = SAFE ] && [ "$unsafe_ok" = 1 ] || { echo "      FAIL: safe=$safe unsafe=$unsafe" >&2; exit 1; }
./native-codegen/eidosc examples/compute.eide -o "$OUT/compute"
out="$("$OUT/compute")"
[ "$out" = '{"trace":[["emit",[42]]]}' ] || { echo "      FAIL: compute=$out" >&2; exit 1; }
echo "      OK: agent_safe=SAFE agent_unsafe=UNSAFE compute=$out"

echo "done — native toolchain built with cc only (no Rust, no Python):"
echo "  native-codegen/check  <file.eide>          # SAFE/UNSAFE"
echo "  native-codegen/eidosc <file.eide> -o <out> # compile to a native executable"
echo "  native-codegen/eidos-pkg [install|publish]"
echo "  native-codegen/eidoc  <file.eide>          # extract eidoc docs -> Markdown"
echo "  native-codegen/eidos-lint <file.eide>      # code-cleanliness diagnostics"
echo "  native-codegen/eidos-fmt  [-w] <file.eide> # canonical gofmt-style formatting"
echo "  native-codegen/eidos-lsp                     # language server (LSP over stdio)"
echo "  native-codegen/eidos-info <file.eide>       # hover facts (types, grants) for the LSP"
