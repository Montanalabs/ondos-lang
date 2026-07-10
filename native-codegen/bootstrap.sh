#!/usr/bin/env bash
# Build the native Ondos toolchain with `cc` only — no Rust, no Python.
#
# The compiler is checked in as C (native-codegen/ondosc.c) and is self-hosting:
# once `cc` builds it, `ondosc` recompiles its own Ondos source (examples/
# compiler_c.wave + imports) to a byte-identical ondosc.c. It then compiles the
# checker (checker3.wave) and the package manager (pkg.wave) to native binaries too.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
RT="native-codegen/runtime"; OUT="native-codegen/build"; MP="$ROOT/examples:$ROOT/stdlib"
CC="${CC:-cc}"   # override to cross/universal-build, e.g. CC="cc -arch arm64 -arch x86_64"
mkdir -p "$OUT"

echo "[1/5] cc builds the native compiler from ondosc.c"
$CC -O2 -pthread -I "$RT" native-codegen/ondosc.c -o "$OUT/ondosc"

echo "[2/5] self-hosting fixpoint: ondosc recompiles its own source"
ONDOS_INPUT=examples/compiler_c.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/ondosc2.c"
if diff -q native-codegen/ondosc.c "$OUT/ondosc2.c" >/dev/null; then echo "      OK: ondosc.c reproduces itself byte-for-byte"
else echo "      FAIL: fixpoint broken (ondosc.c != regenerated)" >&2; exit 1; fi

echo "[3/5] ondosc compiles the checker (checker3.wave) -> native 'check'"
ONDOS_INPUT=examples/checker3.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/checker.c"
$CC -O2 -pthread -I "$RT" "$OUT/checker.c" -o "$OUT/check"
if diff -q "$OUT/checker.c" native-codegen/checker.c >/dev/null; then echo "      OK: checker.c reproduces the checked-in source"
else echo "      note: checker.c differs from the checked-in copy (sources changed?)"; fi

echo "[4/5] ondosc compiles the package manager + doc generator + linter -> native binaries"
ONDOS_INPUT=examples/pkg.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/pkg.c"
$CC -O2 -pthread -I "$RT" "$OUT/pkg.c" -o "$OUT/ondos-pkg"
ONDOS_INPUT=examples/ondoc.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/ondoc.c"
$CC -O2 -pthread -I "$RT" "$OUT/ondoc.c" -o "$OUT/ondoc"
ONDOS_INPUT=examples/lint.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/lint.c"
$CC -O2 -pthread -I "$RT" "$OUT/lint.c" -o "$OUT/ondos-lint"
ONDOS_INPUT=examples/fmt.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/fmt.c"
$CC -O2 -pthread -I "$RT" "$OUT/fmt.c" -o "$OUT/ondos-fmt"
ONDOS_INPUT=examples/info.wave ONDOS_MODPATH="$MP" ONDOS_RAW_EMIT=1 "$OUT/ondosc" > "$OUT/info.c"
$CC -O2 -pthread -I "$RT" "$OUT/info.c" -o "$OUT/ondos-info"
# the LSP server is hand-written C (it shells out to `check`); no runtime/ondosc needed
$CC -O2 -o "$OUT/ondos-lsp" native-codegen/ondos_lsp.c

echo "[5/5] smoke: native check + compile + run"
safe="$(ONDOS_INPUT=examples/agent_safe.wave ONDOS_RAW_EMIT=1 "$OUT/check")"
unsafe="$(ONDOS_INPUT=examples/agent_unsafe.wave ONDOS_RAW_EMIT=1 "$OUT/check")"
case "$unsafe" in UNSAFE|"UNSAFE: "*) unsafe_ok=1;; *) unsafe_ok=0;; esac
[ "$safe" = SAFE ] && [ "$unsafe_ok" = 1 ] || { echo "      FAIL: safe=$safe unsafe=$unsafe" >&2; exit 1; }
./native-codegen/ondosc examples/compute.wave -o "$OUT/compute"
out="$("$OUT/compute")"
[ "$out" = '{"trace":[["emit",[42]]]}' ] || { echo "      FAIL: compute=$out" >&2; exit 1; }
echo "      OK: agent_safe=SAFE agent_unsafe=UNSAFE compute=$out"

echo "done — native toolchain built with cc only (no Rust, no Python):"
echo "  native-codegen/check  <file.wave>          # SAFE/UNSAFE"
echo "  native-codegen/ondosc <file.wave> -o <out> # compile to a native executable"
echo "  native-codegen/ondos-pkg [install|publish]"
echo "  native-codegen/ondoc  <file.wave>          # extract ondoc docs -> Markdown"
echo "  native-codegen/ondos-lint <file.wave>      # code-cleanliness diagnostics"
echo "  native-codegen/ondos-fmt  [-w] <file.wave> # canonical gofmt-style formatting"
echo "  native-codegen/ondos-lsp                     # language server (LSP over stdio)"
echo "  native-codegen/ondos-info <file.wave>       # hover facts (types, grants) for the LSP"
