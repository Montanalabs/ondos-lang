#!/usr/bin/env bash
# Eidos installer for macOS, Linux, and WSL.
#   curl -fsSL https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.sh | bash
#
# Installs the `eidos` and `eidoc` command-line tools into an isolated, self-contained
# runtime under ~/.eidos and links them onto your PATH (default ~/.local/bin). The
# toolchain is pure Python with no third-party dependencies; this script only needs a
# Python 3.11+ interpreter already on the machine — it never touches your system Python
# environment or your global site-packages.
set -euo pipefail

REPO="${EIDOS_REPO:-montanalabs/eidos}"
REF="${EIDOS_REF:-main}"                       # branch, tag, or commit to install
EIDOS_HOME="${EIDOS_HOME:-$HOME/.eidos}"        # isolated runtime lives here
INSTALL_DIR="${EIDOS_INSTALL_DIR:-$HOME/.local/bin}"

# Color only when stdout is a terminal (respects the NO_COLOR convention).
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
  bold=$'\033[1m'; dim=$'\033[2m'; green=$'\033[32m'; red=$'\033[31m'; reset=$'\033[0m'
else
  bold=''; dim=''; green=''; red=''; reset=''
fi

err() { printf '%serror:%s %s\n' "$red$bold" "$reset" "$1" >&2; exit 1; }

# Find a Python 3.11+ interpreter.
find_python() {
  for cand in python3.13 python3.12 python3.11 python3 python; do
    if command -v "$cand" >/dev/null 2>&1; then
      if "$cand" -c 'import sys; raise SystemExit(0 if sys.version_info >= (3, 11) else 1)' 2>/dev/null; then
        printf '%s' "$cand"; return 0
      fi
    fi
  done
  return 1
}

PY="$(find_python)" || err "Python 3.11+ is required but was not found on your PATH.
       Install it from https://www.python.org/downloads/ (or your package manager) and re-run."

printf '\n%sInstalling Eidos%s (Python %s)\n\n' "$bold" "$reset" "$("$PY" -c 'import platform;print(platform.python_version())')"

# Build the isolated runtime: a private venv that nothing else shares.
rm -rf "$EIDOS_HOME/venv"
mkdir -p "$EIDOS_HOME"
"$PY" -m venv "$EIDOS_HOME/venv" || err "could not create a virtual environment (is the venv module available?)"
VPY="$EIDOS_HOME/venv/bin/python"

"$VPY" -m pip install --quiet --upgrade pip >/dev/null 2>&1 || true
printf '%s  fetching the toolchain…%s\n' "$dim" "$reset"
if ! "$VPY" -m pip install --quiet "eidos @ git+https://github.com/${REPO}.git@${REF}"; then
  err "download/build failed for ${REPO}@${REF}
       (check your network, or pin a released tag with EIDOS_REF=v0.1.0)"
fi

# Link the CLIs onto the PATH via thin wrappers that always target the isolated venv.
mkdir -p "$INSTALL_DIR"
for cmd in eidos eidoc; do
  cat > "$INSTALL_DIR/$cmd" <<WRAP
#!/usr/bin/env bash
exec "$EIDOS_HOME/venv/bin/$cmd" "\$@"
WRAP
  chmod +x "$INSTALL_DIR/$cmd"
done

ver="$("$INSTALL_DIR/eidos" --version 2>/dev/null | awk '{print $NF}' || true)"
printf '\n%s✓ Installed%s Eidos%s → %s/{eidos,eidoc}\n' "$green$bold" "$reset" "${ver:+ v$ver}" "$INSTALL_DIR"
printf '%s  runtime:%s %s\n' "$dim" "$reset" "$EIDOS_HOME/venv"

case ":$PATH:" in
  *":$INSTALL_DIR:"*) ;;
  *) printf '\n%sAdd to your PATH:%s  export PATH="%s:$PATH"\n' "$dim" "$reset" "$INSTALL_DIR" ;;
esac

printf '\n%sGet started:%s\n' "$bold" "$reset"
printf '  %seidos new hello.do%s        scaffold a starter program\n' "$bold" "$reset"
printf '  %seidos check hello.do%s      prove it injection-safe (exit 0)\n' "$bold" "$reset"
printf '  %seidos run hello.do%s        run it\n' "$bold" "$reset"
printf '  %seidos --help%s              all commands\n' "$bold" "$reset"
printf '\n%sDocs: https://github.com/montanalabs/eidos%s\n' "$dim" "$reset"
