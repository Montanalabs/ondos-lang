# Eidos install URLs

The one-liners users copy/paste. They fetch `scripts/install.sh` (or `.ps1`) and run it;
the script provisions an isolated Python runtime under `~/.eidos` and links `eidos` +
`eidoc` onto the PATH. No pip, no SDK, no global site-packages touched.

## macOS / Linux / WSL

Vanity host (once `montanalabs.ai/eidos/install.sh` is published):

```bash
curl -fsSL https://montanalabs.ai/eidos/install.sh | bash
```

Directly from the repo (works today, no hosting needed):

```bash
curl -fsSL https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.sh | bash
```

## Windows (PowerShell)

```powershell
irm https://montanalabs.ai/eidos/install.ps1 | iex
```

```powershell
irm https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.ps1 | iex
```

## Overrides (environment variables)

| Variable | Default | Purpose |
|----------|---------|---------|
| `EIDOS_REF` | `main` | Branch / tag / commit to install (e.g. `v0.1.0`) |
| `EIDOS_REPO` | `montanalabs/eidos` | Source repo (`owner/name`) |
| `EIDOS_HOME` | `~/.eidos` | Where the isolated runtime venv lives |
| `EIDOS_INSTALL_DIR` | `~/.local/bin` | Where the `eidos`/`eidoc` launchers are linked |

Example — pin a released tag into a system-wide bin:

```bash
EIDOS_REF=v0.1.0 EIDOS_INSTALL_DIR=/usr/local/bin \
  bash -c "$(curl -fsSL https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.sh)"
```

## Publishing checklist (maintainers)

1. Push `scripts/install.sh` + `scripts/install.ps1` to the default branch of `montanalabs/eidos`.
   The `raw.githubusercontent.com/.../main/...` URLs work the moment they land.
2. (Optional) Serve the vanity redirects so the short URLs resolve:
   - `https://montanalabs.ai/eidos/install.sh`  → the raw `scripts/install.sh`
   - `https://montanalabs.ai/eidos/install.ps1` → the raw `scripts/install.ps1`
3. Tag releases (`v0.1.0`, …) so `EIDOS_REF=v0.1.0` pins are reproducible.

## Uninstall

```bash
rm -rf ~/.eidos ~/.local/bin/eidos ~/.local/bin/eidoc
```
