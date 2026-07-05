# Eidos for VS Code

Syntax highlighting for Eidos (`.eide`) — the trust/consequence keywords
(`quarantined`, `privileged`, `commit`, `using`, `allow`, `budget`), the
`fetch<T>` / `extract<T>` trust boundary, capability modifiers (`grant`,
`confidence`, `cost`, …), and the usual declarations, literals, and comments.

Backed by the shared TextMate grammar (`source.eidos`).

## Install

The [`install.sh`](../../scripts/install.sh) installer does this automatically —
it copies this extension into every editor it detects (VS Code, Cursor, VSCodium,
Windsurf, …). Just reload the editor afterward. The steps below are for installing
it manually or when the installer didn't find your editor.

Pick whichever fits — all three give the same highlighting.

**A. Symlink into your extensions folder (fastest, auto-updates with the repo)**

```sh
ln -s "$(pwd)/editors/vscode" ~/.vscode/extensions/eidos-0.1.0
# then reload VS Code (Cmd/Ctrl+Shift+P → "Developer: Reload Window")
```

(Use `~/.cursor/extensions/` for Cursor, `~/.vscode-server/extensions/` for
VS Code Server / remote.)

**B. Package a `.vsix` and install it**

```sh
npm install -g @vscode/vsce
cd editors/vscode
vsce package                       # produces eidos-0.1.0.vsix
code --install-extension eidos-0.1.0.vsix
```

**C. Run it from source (for hacking on the grammar)**

Open the `editors/vscode` folder in VS Code and press `F5` — an Extension
Development Host window launches with the extension loaded. Edit the grammar and
reload to see changes.

## Verify

Open any `.eide` file (e.g. `examples/agent_safe.eide`). The language indicator in
the status bar should read **Eidos**, and keywords should be colored. If not, run
"Change Language Mode" and pick Eidos, or check that the file extension is `.eide`.

## Notes

- Highlighting only — no language server (no completion, go-to-def, or diagnostics).
  For safety/cleanliness feedback, run `check` and `eidos-lint` from the CLI.
- Colors come from your active VS Code theme (the grammar assigns standard TextMate
  scopes like `keyword.control`, `entity.name.type`, `string.quoted`), so Eidos
  matches the look of every other language under your theme.
