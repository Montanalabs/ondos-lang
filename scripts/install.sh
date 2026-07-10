#!/usr/bin/env bash
# Ondos installer for macOS, Linux, and WSL.
#   curl -fsSL https://raw.githubusercontent.com/Montanalabs/ondos-lang/main/scripts/install.sh | bash
#
# Ondos is a build-from-source, cc-only toolchain: this fetches the source, builds the
# native binaries with a C compiler (via bootstrap.sh), and installs the toolchain to
# ~/.local/share/ondos, wrapping its drivers onto your PATH in ~/.local/bin. It also
# installs the Ondos syntax-highlighting extension into every editor it finds (VS Code,
# Cursor, VSCodium, Windsurf, …; set ONDOS_NO_EDITORS=1 to skip). No Node.js, no Rust,
# no Python.
#
# By default this tracks the main branch and BUILDS from source (needs a C compiler).
# Pinning a release downloads PREBUILT binaries instead (fast path, no build) when an
# asset exists for your platform, falling back to source otherwise:
#   ONDOS_VERSION=latest curl -fsSL … | bash   (or ONDOS_VERSION=v1.0.1)
# Note: ondosc still needs a C compiler to compile YOUR programs (Ondos emits C).
set -euo pipefail

REPO="${ONDOS_REPO:-Montanalabs/ondos-lang}"
BRANCH="${ONDOS_BRANCH:-main}"
VERSION="${ONDOS_VERSION:-}"   # a release tag (e.g. v0.1.0), "latest", or empty to track $BRANCH
ONDOS_HOME="${ONDOS_HOME:-$HOME/.local/share/ondos}"
INSTALL_DIR="${ONDOS_INSTALL_DIR:-$HOME/.local/bin}"

# Color only when stdout is a terminal (respects the NO_COLOR convention). The brand
# accent is #00bcd4, rendered as a 24-bit truecolor escape.
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
  bold=$'\033[1m'; dim=$'\033[2m'; cyan=$'\033[38;2;0;188;212m'; red=$'\033[31m'; reset=$'\033[0m'; tty=1
else
  bold=''; dim=''; cyan=''; red=''; reset=''; tty=0
fi

# --- progress bar (interactive), or plain phase lines (piped / CI) ------------
BAR_W=26
bar() { # pct label — redraw a single-line bar in place
  local pct=$1 label=$2 i done_c='' rest='' filled
  filled=$(( pct * BAR_W / 100 ))
  for ((i = 0; i < BAR_W; i++)); do if [ "$i" -lt "$filled" ]; then done_c+='█'; else rest+='░'; fi; done
  printf '\r  %s%s%s%s%s %3d%%  %-30s' "$cyan" "$done_c" "$dim" "$rest" "$reset" "$pct" "$label"
}
phase() { # pct label
  if [ "$tty" = 1 ]; then bar "$1" "$2"; else printf '%s→%s %s\n' "$cyan" "$reset" "$2"; fi
}
bar_end() { [ "$tty" = 1 ] && printf '\n' || true; }

err() { [ "$tty" = 1 ] && printf '\n'; printf '%serror:%s %s\n' "$red$bold" "$reset" "$1" >&2; exit 1; }
have() { command -v "$1" >/dev/null 2>&1; }

# Detect a C compiler. It is required to build from source, and ondosc always needs it to
# compile your programs (Ondos emits C); the prebuilt-binary fast path does not need it to
# install. So detect here (non-fatal) and enforce it only where a build actually happens.
CC="${CC:-}"
if [ -z "$CC" ]; then
  if have cc; then CC=cc; elif have gcc; then CC=gcc; elif have clang; then CC=clang; fi
fi

os="$(uname -s)"; arch="$(uname -m)"
case "$os" in
  Darwin) os="darwin" ;;
  Linux)  os="linux" ;;
  *) err "unsupported OS: $os" ;;
esac
case "$arch" in
  x86_64|amd64)  arch="x64" ;;
  arm64|aarch64) arch="arm64" ;;
esac

# Resolve what to fetch: an explicit version tag (or "latest") pins a reproducible
# install; otherwise track $BRANCH (the default). Tags and branches are both git refs.
ref="$BRANCH"; ref_kind="branch"; label="$BRANCH"
if [ -n "$VERSION" ]; then
  if [ "$VERSION" = "latest" ]; then
    latest_url="$(curl -fsSLI -o /dev/null -w '%{url_effective}' "https://github.com/${REPO}/releases/latest" 2>/dev/null || true)"
    case "$latest_url" in
      */releases/tag/*) VERSION="${latest_url##*/tag/}" ;;
      *) err "could not resolve the latest release of ${REPO} (no releases yet? pin one with ONDOS_VERSION=v0.1.0)" ;;
    esac
  fi
  ref="$VERSION"; ref_kind="tag"; label="$VERSION"
fi

printf '\n%sInstalling %sONDOS%s %s%s%s for %s-%s %s(cc: %s)%s\n\n' \
  "$bold" "$cyan" "$reset$bold" "$dim" "$label" "$reset" "$os" "$arch" "$dim" "$CC" "$reset"

# Fast path: a pinned release (ONDOS_VERSION=<tag>|latest) ships prebuilt binaries —
# download them instead of building. The default (tracking a branch) always builds from
# source, and any platform without a matching asset falls back to source too.
got_binary=0
if [ -n "$VERSION" ] && have curl && have tar; then
  asset="ondos-${os}-${arch}.tar.gz"
  binurl="https://github.com/${REPO}/releases/download/${ref}/${asset}"
  if curl -fsIL "$binurl" >/dev/null 2>&1; then   # asset exists for this platform
    printf '%s→%s downloading prebuilt %s\n' "$cyan" "$reset" "$asset"
    tmp="$(mktemp)"
    if [ "$tty" = 1 ]; then curl -fSL --progress-bar "$binurl" -o "$tmp"; else curl -fsSL "$binurl" -o "$tmp"; fi
    rm -rf "$ONDOS_HOME"; mkdir -p "$ONDOS_HOME"
    tar -xzf "$tmp" -C "$ONDOS_HOME" || err "extract failed"
    rm -f "$tmp"
    got_binary=1
  else
    printf '%s  no prebuilt binary for %s-%s @ %s — building from source%s\n' "$dim" "$os" "$arch" "$ref" "$reset"
  fi
fi

if [ "$got_binary" = 0 ]; then
  [ -n "$CC" ] || err "no C compiler found to build from source (need cc/gcc/clang). On macOS: xcode-select --install. Or install a pinned release binary with ONDOS_VERSION=latest."
  # [1/4] Fetch the source into ONDOS_HOME (git clone, or a tarball via curl+tar).
  phase 6 "fetching source"
  mkdir -p "$(dirname "$ONDOS_HOME")"
  if have git; then
    if [ -d "$ONDOS_HOME/.git" ]; then
      git -C "$ONDOS_HOME" fetch --depth 1 origin "$ref" >/dev/null 2>&1 || err "git fetch failed for $ref"
      git -C "$ONDOS_HOME" reset --hard FETCH_HEAD >/dev/null 2>&1 || err "git reset failed"
    else
      rm -rf "$ONDOS_HOME"
      git clone --depth 1 --branch "$ref" "https://github.com/${REPO}.git" "$ONDOS_HOME" >/dev/null 2>&1 \
        || err "git clone failed: https://github.com/${REPO}.git @ $ref"
    fi
  elif have curl && have tar; then
    if [ "$ref_kind" = "tag" ]; then tarurl="https://github.com/${REPO}/archive/refs/tags/${ref}.tar.gz"
    else tarurl="https://github.com/${REPO}/archive/refs/heads/${ref}.tar.gz"; fi
    rm -rf "$ONDOS_HOME"; mkdir -p "$ONDOS_HOME"
    tmp="$(mktemp)"
    curl -fSL "$tarurl" -o "$tmp" >/dev/null 2>&1 || err "download failed: $tarurl"
    tar -xzf "$tmp" -C "$ONDOS_HOME" --strip-components=1 || err "extract failed"
    rm -f "$tmp"
  else
    err "need git, or curl + tar, to fetch the source"
  fi

  # [2/4] Build the toolchain with the C compiler (the long pole — animate the bar).
  phase 22 "building the toolchain (cc)"
  if [ "$tty" = 1 ]; then
    CC="$CC" bash "$ONDOS_HOME/native-codegen/bootstrap.sh" >/dev/null 2>&1 &
    bpid=$!; p=22
    while kill -0 "$bpid" 2>/dev/null; do
      bar "$p" "building the toolchain (cc)"
      [ "$p" -lt 74 ] && p=$((p + 1))
      sleep 0.3
    done
    wait "$bpid" || err "build failed — re-run: CC=$CC bash $ONDOS_HOME/native-codegen/bootstrap.sh"
  else
    CC="$CC" bash "$ONDOS_HOME/native-codegen/bootstrap.sh" >/dev/null 2>&1 \
      || err "build failed — re-run: CC=$CC bash $ONDOS_HOME/native-codegen/bootstrap.sh"
  fi
fi

# [3/4] Wrap each driver onto PATH. The drivers resolve the repo relative to their own
# location, so they must run in place inside ONDOS_HOME — wrap, don't symlink.
phase 82 "installing tools"
mkdir -p "$INSTALL_DIR"
for tool in ondos ondosc check ondoc ondos-pkg ondos-lint ondos-fmt; do
  wrapper="$INSTALL_DIR/$tool"
  printf '#!/usr/bin/env bash\nexec "%s/native-codegen/%s" "$@"\n' "$ONDOS_HOME" "$tool" > "$wrapper"
  chmod +x "$wrapper"
done

# [4/4] Install the Ondos syntax-highlighting extension into every editor we can find.
# It is a plain declarative (grammar) package, so a folder copy into each editor's
# extensions dir is all it needs — no Node, no vsce. Set ONDOS_NO_EDITORS=1 to skip.
phase 92 "installing editor support"
EXT_SRC="$ONDOS_HOME/editors/vscode"
editors_installed=""
if [ -z "${ONDOS_NO_EDITORS:-}" ] && [ -d "$EXT_SRC" ]; then
  ver="$(sed -n 's/.*"version"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p' "$EXT_SRC/package.json" | head -1)"
  dest_name="montanalabs.ondos-${ver:-0.1.0}"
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
      elabel="$(basename "$(dirname "$extdir")")"; elabel="${elabel#.}"
      editors_installed="${editors_installed:+$editors_installed, }$elabel"
    fi
  done
fi

phase 100 "done"
bar_end

# Self-check: run the umbrella command by absolute path (independent of PATH) so a
# successful build is confirmed and the version is shown at install time.
ondos_ver="$("$INSTALL_DIR/ondos" version 2>/dev/null || echo "ondos (version unknown)")"
printf '\n%s✓ Installed%s %s%s%s → %s\n' "$cyan$bold" "$reset" "$cyan" "$ondos_ver" "$reset" "$ONDOS_HOME"
printf '%s  toolchain on PATH:%s ondos, ondosc, check, ondoc, ondos-pkg, ondos-lint, ondos-fmt  (in %s)\n' \
  "$dim" "$reset" "$INSTALL_DIR"
[ -n "$CC" ] || printf '%s  note:%s ondosc / ondos build / run need a C compiler (cc/gcc/clang) to compile programs; check / lint / fmt work without one\n' "$dim" "$reset"
if [ -n "$editors_installed" ]; then
  printf '%s  editor highlighting:%s installed for %s %s(reload the editor to activate)%s\n' \
    "$dim" "$reset" "$editors_installed" "$dim" "$reset"
elif [ -z "${ONDOS_NO_EDITORS:-}" ]; then
  printf '%s  editor highlighting:%s no editor detected — see %s/editors/vscode/README.md\n' \
    "$dim" "$reset" "$ONDOS_HOME"
fi
case ":$PATH:" in
  *":$INSTALL_DIR:"*) ;;
  *) printf '\n%sAdd to your PATH:%s  export PATH="%s:$PATH"\n' "$dim" "$reset" "$INSTALL_DIR" ;;
esac

printf '\n%sGet started:%s\n' "$bold" "$reset"
printf '  %sondos init%s myapp %s&&%s cd myapp   scaffold a new injection-safe project\n' "$bold" "$reset" "$dim" "$reset"
printf '  %sondos run%s   main.wave          check (gate on SAFE), compile, and run\n' "$bold" "$reset"
printf '  %sondos check%s main.wave          prove a program injection-safe (SAFE / UNSAFE)\n' "$bold" "$reset"
printf '\n%sDocs: https://github.com/%s%s\n' "$dim" "$REPO" "$reset"
