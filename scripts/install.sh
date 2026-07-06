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
#
# By default this tracks the main branch. Pin a reproducible release with
# EIDOS_VERSION, e.g.  EIDOS_VERSION=v0.1.0 curl -fsSL … | bash  (or EIDOS_VERSION=latest).
set -euo pipefail

REPO="${EIDOS_REPO:-Montanalabs/eidos-lang}"
BRANCH="${EIDOS_BRANCH:-main}"
VERSION="${EIDOS_VERSION:-}"   # a release tag (e.g. v0.1.0), "latest", or empty to track $BRANCH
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

# Resolve what to fetch: an explicit version tag (or "latest") pins a reproducible
# install; otherwise track $BRANCH (the default). Tags and branches are both git refs.
ref="$BRANCH"; ref_kind="branch"; label="$BRANCH"
if [ -n "$VERSION" ]; then
  if [ "$VERSION" = "latest" ]; then
    latest_url="$(curl -fsSLI -o /dev/null -w '%{url_effective}' "https://github.com/${REPO}/releases/latest" 2>/dev/null || true)"
    case "$latest_url" in
      */releases/tag/*) VERSION="${latest_url##*/tag/}" ;;
      *) err "could not resolve the latest release of ${REPO} (no releases yet? pin one with EIDOS_VERSION=v0.1.0)" ;;
    esac
  fi
  ref="$VERSION"; ref_kind="tag"; label="$VERSION"
fi

printf '\n%sInstalling %sEIDOS%s %s%s%s for %s-%s %s(cc: %s)%s\n\n' \
  "$bold" "$cyan" "$reset$bold" "$dim" "$label" "$reset" "$os" "$arch" "$dim" "$CC" "$reset"

# Fetch the source into EIDOS_HOME (git clone, or a tarball via curl+tar as a fallback).
mkdir -p "$(dirname "$EIDOS_HOME")"
if have git; then
  if [ -d "$EIDOS_HOME/.git" ]; then
    printf '%s→%s updating %s to %s\n' "$cyan" "$reset" "$EIDOS_HOME" "$ref"
    git -C "$EIDOS_HOME" fetch --depth 1 origin "$ref" >/dev/null 2>&1 || err "git fetch failed for $ref"
    git -C "$EIDOS_HOME" reset --hard FETCH_HEAD >/dev/null 2>&1 || err "git reset failed"
  else
    printf '%s→%s cloning %s@%s\n' "$cyan" "$reset" "$REPO" "$ref"
    rm -rf "$EIDOS_HOME"
    git clone --depth 1 --branch "$ref" "https://github.com/${REPO}.git" "$EIDOS_HOME" >/dev/null 2>&1 \
      || err "git clone failed: https://github.com/${REPO}.git @ $ref"
  fi
elif have curl && have tar; then
  if [ "$ref_kind" = "tag" ]; then tarurl="https://github.com/${REPO}/archive/refs/tags/${ref}.tar.gz"
  else tarurl="https://github.com/${REPO}/archive/refs/heads/${ref}.tar.gz"; fi
  printf '%s→%s downloading %s@%s\n' "$cyan" "$reset" "$REPO" "$ref"
  rm -rf "$EIDOS_HOME"; mkdir -p "$EIDOS_HOME"
  tmp="$(mktemp)"
  curl -fSL --progress-bar "$tarurl" -o "$tmp" || err "download failed: $tarurl"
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
for tool in eidos eidosc check eidoc eidos-pkg eidos-lint eidos-fmt; do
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

# Self-check: run the umbrella command by absolute path (independent of PATH) so a
# successful build is confirmed and the version is shown at install time.
eidos_ver="$("$INSTALL_DIR/eidos" version 2>/dev/null || echo "eidos (version unknown)")"
printf '\n%s✓ Installed%s %s%s%s → %s\n' "$cyan$bold" "$reset" "$cyan" "$eidos_ver" "$reset" "$EIDOS_HOME"
printf '%s  toolchain on PATH:%s eidos, eidosc, check, eidoc, eidos-pkg, eidos-lint, eidos-fmt  (in %s)\n' \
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
printf '  %seidos init%s myapp %s&&%s cd myapp   scaffold a new injection-safe project\n' "$bold" "$reset" "$dim" "$reset"
printf '  %seidos run%s   main.eide          check (gate on SAFE), compile, and run\n' "$bold" "$reset"
printf '  %seidos check%s main.eide          prove a program injection-safe (SAFE / UNSAFE)\n' "$bold" "$reset"
printf '\n%sDocs: https://github.com/%s%s\n' "$dim" "$REPO" "$reset"
