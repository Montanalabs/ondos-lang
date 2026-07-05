#!/usr/bin/env bash
# Eidos installer for macOS, Linux, and WSL.
#   curl -fsSL https://raw.githubusercontent.com/Montanalabs/eidos-lang/main/scripts/install.sh | bash
#
# Eidos is a build-from-source, cc-only toolchain: this fetches the source, builds the
# native binaries with a C compiler (via bootstrap.sh), and installs the toolchain to
# ~/.local/share/eidos, wrapping its drivers onto your PATH in ~/.local/bin. It also
# installs the Eidos syntax-highlighting extension into every editor it finds (VS Code,
# Cursor, VSCodium, Windsurf, …; set EIDOS_NO_EDITORS=1 to skip). No Node.js, no Rust,
# no Python — only a C compiler is required.
set -euo pipefail

REPO="${EIDOS_REPO:-Montanalabs/eidos-lang}"
BRANCH="${EIDOS_BRANCH:-main}"
EIDOS_HOME="${EIDOS_HOME:-$HOME/.local/share/eidos}"
INSTALL_DIR="${EIDOS_INSTALL_DIR:-$HOME/.local/bin}"

# Color only when stdout is a terminal (respects the NO_COLOR convention). The brand
# accent is #00bcd4, rendered as a 24-bit truecolor escape.
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
  bold=$'\033[1m'; dim=$'\033[2m'; cyan=$'\033[38;2;0;188;212m'; red=$'\033[31m'; reset=$'\033[0m'
else
  bold=''; dim=''; cyan=''; red=''; reset=''
fi

err() { printf '%serror:%s %s\n' "$red$bold" "$reset" "$1" >&2; exit 1; }
have() { command -v "$1" >/dev/null 2>&1; }

# A C compiler is required — it builds the toolchain and every program eidosc compiles.
CC="${CC:-}"
if [ -z "$CC" ]; then
  if have cc; then CC=cc; elif have gcc; then CC=gcc; elif have clang; then CC=clang; fi
fi
[ -n "$CC" ] || err "no C compiler found (need cc/gcc/clang). On macOS: xcode-select --install"

os="$(uname -s)"; arch="$(uname -m)"
case "$os" in
  Darwin) os="darwin" ;;
  Linux)  os="linux" ;;
  *) err "unsupported OS: $os" ;;
esac

printf '\n%sInstalling %sEIDOS%s for %s-%s %s(cc: %s)%s\n\n' \
  "$bold" "$cyan" "$reset$bold" "$os" "$arch" "$dim" "$CC" "$reset"

# Fetch the source into EIDOS_HOME (git clone, or a tarball via curl+tar as a fallback).
mkdir -p "$(dirname "$EIDOS_HOME")"
if have git; then
  if [ -d "$EIDOS_HOME/.git" ]; then
    printf '%s→%s updating %s\n' "$cyan" "$reset" "$EIDOS_HOME"
    git -C "$EIDOS_HOME" fetch --depth 1 origin "$BRANCH" >/dev/null 2>&1 || err "git fetch failed"
    git -C "$EIDOS_HOME" reset --hard "origin/$BRANCH" >/dev/null 2>&1 || err "git reset failed"
  else
    printf '%s→%s cloning %s\n' "$cyan" "$reset" "$REPO"
    rm -rf "$EIDOS_HOME"
    git clone --depth 1 --branch "$BRANCH" "https://github.com/${REPO}.git" "$EIDOS_HOME" >/dev/null 2>&1 \
      || err "git clone failed: https://github.com/${REPO}.git"
  fi
elif have curl && have tar; then
  printf '%s→%s downloading %s tarball\n' "$cyan" "$reset" "$REPO"
  rm -rf "$EIDOS_HOME"; mkdir -p "$EIDOS_HOME"
  tmp="$(mktemp)"
  curl -fSL --progress-bar "https://github.com/${REPO}/archive/refs/heads/${BRANCH}.tar.gz" -o "$tmp" \
    || err "download failed"
  tar -xzf "$tmp" -C "$EIDOS_HOME" --strip-components=1 || err "extract failed"
  rm -f "$tmp"
else
  err "need git, or curl + tar, to fetch the source"
fi

# Build the toolchain with the C compiler (compiler + checker + package manager + linter).
printf '\n%s→%s building the toolchain with %s\n\n' "$cyan" "$reset" "$CC"
CC="$CC" bash "$EIDOS_HOME/native-codegen/bootstrap.sh" >/dev/null 2>&1 \
  || err "build failed — re-run: CC=$CC bash $EIDOS_HOME/native-codegen/bootstrap.sh"

# Wrap each driver onto PATH. The drivers resolve the repo relative to their own
# location, so they must run in place inside EIDOS_HOME — wrap, don't symlink.
mkdir -p "$INSTALL_DIR"
for tool in eidosc check eidoc eidos-pkg eidos-lint; do
  wrapper="$INSTALL_DIR/$tool"
  printf '#!/usr/bin/env bash\nexec "%s/native-codegen/%s" "$@"\n' "$EIDOS_HOME" "$tool" > "$wrapper"
  chmod +x "$wrapper"
done

# Install the Eidos syntax-highlighting extension into every editor we can find.
# It is a plain declarative (grammar) package, so a folder copy into each editor's
# extensions dir is all it needs — no Node, no vsce. Set EIDOS_NO_EDITORS=1 to skip.
EXT_SRC="$EIDOS_HOME/editors/vscode"
editors_installed=""
if [ -z "${EIDOS_NO_EDITORS:-}" ] && [ -d "$EXT_SRC" ]; then
  ver="$(sed -n 's/.*"version"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p' "$EXT_SRC/package.json" | head -1)"
  dest_name="montanalabs.eidos-${ver:-0.1.0}"
  # "<extensions dir>|<launcher cmd>" per editor family (macOS/Linux/WSL layout).
  # Install when the editor's extensions dir already exists OR its CLI is on PATH.
  for pair in \
    "$HOME/.vscode/extensions|code" \
    "$HOME/.vscode-insiders/extensions|code-insiders" \
    "$HOME/.vscode-server/extensions|" \
    "$HOME/.vscode-oss/extensions|" \
    "$HOME/.vscodium/extensions|codium" \
    "$HOME/.cursor/extensions|cursor" \
    "$HOME/.cursor-server/extensions|" \
    "$HOME/.windsurf/extensions|windsurf" \
    "$HOME/.trae/extensions|trae" \
    "$HOME/.positron/extensions|" \
  ; do
    extdir="${pair%%|*}"; cli="${pair##*|}"
    if [ -d "$extdir" ] || { [ -n "$cli" ] && have "$cli"; }; then
      target="$extdir/$dest_name"
      mkdir -p "$extdir" && rm -rf "$target" && mkdir -p "$target" && cp -R "$EXT_SRC/." "$target/" || continue
      label="$(basename "$(dirname "$extdir")")"; label="${label#.}"
      editors_installed="${editors_installed:+$editors_installed, }$label"
    fi
  done
fi

printf '\n%s✓ Installed%s %sEIDOS%s → %s\n' "$cyan$bold" "$reset" "$cyan" "$reset" "$EIDOS_HOME"
printf '%s  toolchain on PATH:%s eidosc, check, eidoc, eidos-pkg, eidos-lint  (in %s)\n' \
  "$dim" "$reset" "$INSTALL_DIR"
if [ -n "$editors_installed" ]; then
  printf '%s  editor highlighting:%s installed for %s %s(reload the editor to activate)%s\n' \
    "$dim" "$reset" "$editors_installed" "$dim" "$reset"
elif [ -z "${EIDOS_NO_EDITORS:-}" ]; then
  printf '%s  editor highlighting:%s no editor detected — see %s/editors/vscode/README.md\n' \
    "$dim" "$reset" "$EIDOS_HOME"
fi
case ":$PATH:" in
  *":$INSTALL_DIR:"*) ;;
  *) printf '\n%sAdd to your PATH:%s  export PATH="%s:$PATH"\n' "$dim" "$reset" "$INSTALL_DIR" ;;
esac

printf '\n%sGet started:%s\n' "$bold" "$reset"
printf '  %scheck%s      app.eide          prove a program injection-safe (SAFE / UNSAFE)\n' "$bold" "$reset"
printf '  %seidosc%s     app.eide -o app   compile to a native executable\n' "$bold" "$reset"
printf '  %seidos-lint%s app.eide          code-cleanliness diagnostics\n' "$bold" "$reset"
printf '\n%sDocs: https://github.com/%s%s\n' "$dim" "$REPO" "$reset"
