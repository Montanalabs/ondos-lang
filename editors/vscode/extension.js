// Eidos VS Code client — launches the `eidos-lsp` language server (a small native
// binary that shells out to the Eidos checker) and wires its diagnostics into the
// editor. The server does all the work; this file is only the glue VS Code requires
// (its extension host is Node, so the client must be JS — the server itself is C).
//
// Requires `npm install` in this directory once to fetch vscode-languageclient.

const path = require("path");
const fs = require("fs");
const { workspace, window } = require("vscode");
const { LanguageClient, TransportKind } = require("vscode-languageclient/node");

let client;

/** Resolve the eidos-lsp executable: explicit setting, then the workspace's
 *  native-codegen/eidos-lsp, then bare "eidos-lsp" on PATH. */
function resolveServer() {
  const configured = workspace.getConfiguration("eidos").get("server.path");
  if (configured && configured.trim()) return configured.trim();

  for (const folder of workspace.workspaceFolders || []) {
    const p = path.join(folder.uri.fsPath, "native-codegen", "eidos-lsp");
    if (fs.existsSync(p)) return p;
  }
  return "eidos-lsp"; // fall back to PATH
}

function activate(context) {
  if (!workspace.getConfiguration("eidos").get("diagnostics.enable")) return;

  const command = resolveServer();
  const serverOptions = {
    run:   { command, transport: TransportKind.stdio },
    debug: { command, transport: TransportKind.stdio },
  };
  const clientOptions = {
    documentSelector: [
      { scheme: "file", language: "eidos" },
      { scheme: "untitled", language: "eidos" },
    ],
    // The server needs the file saved-ish on disk to resolve imports; it writes a
    // temp file itself, so full-text sync (the default) is all it needs.
  };

  client = new LanguageClient("eidos", "Eidos Language Server", serverOptions, clientOptions);
  client.start().catch((err) => {
    window.showErrorMessage(
      `Eidos: could not start the language server (${command}). ` +
      `Run native-codegen/bootstrap.sh, or set "eidos.server.path". (${err.message || err})`
    );
  });
  context.subscriptions.push({ dispose: () => client && client.stop() });
}

function deactivate() {
  return client ? client.stop() : undefined;
}

module.exports = { activate, deactivate };
