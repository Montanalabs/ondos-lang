#!/usr/bin/env bash
# Verify that the checked-in bootstrap bytecode is exactly what the built `eidos`
# binary emits when it compiles the toolchain source — i.e. the trusted core is
# reproducible and has no opaque provenance. Also checks recorded SHA256SUMS.
#
# Usage: ./scripts/verify-bootstrap.sh [path-to-eidos-binary]
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root"

BIN="${1:-native-vm/target/release/eidos}"
if [ ! -x "$BIN" ]; then
  echo "building eidos (no binary at $BIN)..." >&2
  (cd native-vm && cargo build --release) >&2
  BIN="native-vm/target/release/eidos"
fi

tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
fail=0

check() {   # <source.do> <embedded.bc.json>
  local src="$1" emb="$2"
  "$BIN" compile "$src" > "$tmp/out.json"
  if diff -q "$tmp/out.json" "$emb" >/dev/null; then
    echo "  ok   $emb  (reproduced from $src)"
  else
    echo "  FAIL $emb  differs from a fresh compile of $src"; fail=1
  fi
}

echo "Reproducing embedded bootstrap from source:"
check examples/compiler.do native-vm/bootstrap/compiler.bc.json
check examples/checker3.do native-vm/bootstrap/checker3.bc.json

# Also run the in-process check (exercises the embedded source path).
echo "In-process re-derivation:"
"$BIN" bootstrap --verify

# Recorded checksums, if present.
sums="native-vm/bootstrap/SHA256SUMS"
if [ -f "$sums" ]; then
  echo "Checking $sums:"
  if command -v shasum >/dev/null 2>&1; then (cd native-vm/bootstrap && shasum -a 256 -c SHA256SUMS)
  else (cd native-vm/bootstrap && sha256sum -c SHA256SUMS); fi
fi

if [ "$fail" -eq 0 ]; then echo "bootstrap reproducible ✓"; else echo "bootstrap NOT reproducible ✗" >&2; exit 1; fi
