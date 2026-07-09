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

function exists(p) { try { return fs.existsSync(p); } catch (_) { return false; } }

/** Walk up from `startDir`; at each ancestor look for the server inside a checkout
 *  (`native-codegen/eidos-lsp`) or a sibling `eidos-lang/` checkout. Finds the server
 *  even when the open file lives in a *different* repo than eidos-lang. */
function findUpward(startDir) {
  let dir = startDir;
  for (let i = 0; i < 40 && dir; i++) {
    for (const c of [
      path.join(dir, "native-codegen", "eidos-lsp"),
      path.join(dir, "eidos-lang", "native-codegen", "eidos-lsp"),
    ]) {
      if (exists(c)) return c;
    }
    const parent = path.dirname(dir);
    if (parent === dir) break;
    dir = parent;
  }
  return null;
}

/** Resolve the eidos-lsp executable: explicit setting → walk up from the open file
 *  and each workspace folder → standard install locations → bare name on PATH. */
function resolveServer() {
  const configured = workspace.getConfiguration("eidos").get("server.path");
  if (configured && configured.trim()) return configured.trim();

  const starts = [];
  const active = window.activeTextEditor;
  if (active && active.document.uri.scheme === "file") {
    starts.push(path.dirname(active.document.uri.fsPath));
  }
  for (const folder of workspace.workspaceFolders || []) starts.push(folder.uri.fsPath);
  for (const s of starts) { const hit = findUpward(s); if (hit) return hit; }

  const home = process.env.HOME || "";
  for (const c of [
    path.join(home, ".eidos", "bin", "eidos-lsp"),
    "/usr/local/bin/eidos-lsp",
    "/opt/eidos/native-codegen/eidos-lsp",
  ]) {
    if (exists(c)) return c;
  }
  return "eidos-lsp"; // last resort: rely on $PATH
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
