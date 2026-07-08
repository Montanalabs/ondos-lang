# Eidos for VS Code

Syntax highlighting **and live checker diagnostics** for Eidos (`.eide`).

- **Highlighting** — the trust/consequence keywords (`quarantined`, `privileged`,
  `commit`, `using`, `allow`, `budget`), the `fetch<T>` / `extract<T>` trust
  boundary, capability modifiers (`grant`, `confidence`, `cost`, …), and the usual
  declarations, literals, and comments. Backed by the shared TextMate grammar
  (`source.eidos`).
- **Diagnostics (LSP)** — as you type, the [`eidos-lsp`](../../native-codegen/eidos-lsp)
  language server runs the Eidos checker and reports verdicts inline: `PARSE ERROR`
  and `ILL-FORMED` (undefined names, wrong arity, base-type faults, non-exhaustive
  `match`) land on the exact line; an `UNSAFE` program (a tainted value can reach a
  sink or drive control flow) is flagged at file scope. A `SAFE` program shows no
  diagnostics.

- **Hover** — hover a type name to see its variant domain (`Cmd = Approve | Deny |
  Escalate`) and that it's a valid `extract<T>` target; a capability to see its
  grant modifiers (`cost 5 irreversible`); a variant to see its type; a function to
  see its signature.
- **Go-to-definition** — jump from any use of a function, type, capability, or
  variant to its declaration (F12 / ⌘-click), including across `import`s.
- **Completion** — every declared symbol (capabilities, types, functions,
  variants) with the right icon; the editor filters by prefix.

The server is a small native binary that shells out to `check` (diagnostics) and
`eidos-info` (hover) — it re-implements no analysis, so what you see is exactly the
checker's verdict and the program's own declarations. The same server works in any
LSP editor (Neovim, Emacs, Zed, Helix); this extension is just the VS Code client.

## Setup

Two one-time steps: build the toolchain (for the server), and fetch the client dep.

```sh
# 1. build the native toolchain — produces native-codegen/build/eidos-lsp
./native-codegen/bootstrap.sh

# 2. fetch the VS Code language-client dependency
cd editors/vscode && npm install
```

Then install the extension (pick one):

**A. Symlink into your extensions folder (fastest, auto-updates with the repo)**

```sh
ln -s "$(pwd)/editors/vscode" ~/.vscode/extensions/eidos-1.1.0
# then reload VS Code (Cmd/Ctrl+Shift+P → "Developer: Reload Window")
```

(Use `~/.cursor/extensions/` for Cursor, `~/.vscode-server/extensions/` for
VS Code Server / remote.)

**B. Package a `.vsix` and install it**

```sh
npm install -g @vscode/vsce
cd editors/vscode && npm install
vsce package                       # produces eidos-1.1.0.vsix (bundles node_modules)
code --install-extension eidos-1.1.0.vsix
```

**C. Run it from source (for hacking)**

Open the `editors/vscode` folder in VS Code and press `F5` — an Extension
Development Host launches with the extension loaded.

## Finding the server

The client auto-detects the server in this order:

1. the `eidos.server.path` setting, if set;
2. `native-codegen/eidos-lsp` in the open workspace;
3. `eidos-lsp` on your `PATH`.

If you work on `.eide` files outside the repo, either put `native-codegen/eidos-lsp`
on your `PATH` or set `eidos.server.path` to its absolute path. Set
`eidos.diagnostics.enable` to `false` to keep highlighting but turn off the server.

## Verify

Open any `.eide` file. The status bar should read **Eidos**. Type a broken line —
e.g. `privileged { emit(5 / 2) }` (integer division isn't allowed) — and a red
squiggle with `type error: division '/' needs decimals` should appear on that line.

## Notes

- Diagnostics come from the same `check` the CLI runs; `eidos-lint` (cleanliness)
  is still a separate CLI tool.
- Colors come from your active VS Code theme (standard TextMate scopes), so Eidos
  matches every other language under your theme.
