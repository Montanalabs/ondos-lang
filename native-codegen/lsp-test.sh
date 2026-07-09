#!/usr/bin/env bash
# lsp-test.sh — drive the Eidos language server (eidos-lsp) through one JSON-RPC
# session over stdio and assert it reports the right diagnostics. The server only
# surfaces `check` verdicts, so this also guards the verdict->diagnostic mapping.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
LSP="$ROOT/native-codegen/eidos-lsp"
[ -x "$ROOT/native-codegen/build/eidos-lsp" ] || { echo "lsp: run native-codegen/bootstrap.sh first" >&2; exit 1; }

tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT

# Build a framed LSP session: initialize, three didOpens, shutdown, exit.
python3 - "$tmp" > "$tmp/session.bin" <<'PY'
import sys, json
tmp = sys.argv[1]
uri = "file://%s/doc.eide" % tmp
def frame(o):
    s = json.dumps(o); return "Content-Length: %d\r\n\r\n%s" % (len(s), s)
def opendoc(text, ver):
    return {"jsonrpc":"2.0","method":"textDocument/didOpen",
            "params":{"textDocument":{"uri":uri,"languageId":"eidos","version":ver,"text":text}}}
def hover(i, l, c):
    return {"jsonrpc":"2.0","id":i,"method":"textDocument/hover",
            "params":{"textDocument":{"uri":uri},"position":{"line":l,"character":c}}}
def definition(i, l, c):
    return {"jsonrpc":"2.0","id":i,"method":"textDocument/definition",
            "params":{"textDocument":{"uri":uri},"position":{"line":l,"character":c}}}
msgs = [
    {"jsonrpc":"2.0","id":1,"method":"initialize","params":{}},
    opendoc("grant emit\nprivileged { emit(5 / 2) }\n", 1),                 # ILL-FORMED @ line 2
    opendoc("grant runTool\nlet u = fetch<web>\nprivileged { runTool(u) }\n", 2),  # UNSAFE
    opendoc("grant emit\nprivileged { emit(1) }\n", 3),                     # SAFE -> cleared
    # hover: a doc with a closed type + a modified grant, then hover each
    opendoc("grant runTool cost 5 irreversible\ntype Cmd = Approve | Deny\nprivileged { runTool(Approve) }\n", 4),
    hover(10, 1, 6),   # Cmd    (type domain)
    hover(11, 0, 8),   # runTool (grant modifiers)
    hover(12, 1, 12),  # Approve (variant -> type)
    definition(20, 2, 15),  # use of runTool on line 2 -> declared line 0
    # cross-file: import stdlib/strings and jump to a function defined there
    opendoc('grant emit\nimport strings\nprivileged { emit(join(["a"], "-")) }\n', 5),
    definition(21, 2, 20),  # use of join -> stdlib/strings.eide
    # polish: doc-comment hover, transitive import (eidos_ast -> strings), completion
    opendoc('grant emit\n## Doubles its argument.\nfn dbl(x) { return x * 2 }\nimport eidos_ast\nprivileged { emit(join([dbl(1)], "-")) }\n', 6),
    hover(22, 2, 4),         # dbl -> signature + doc comment
    definition(23, 4, 20),   # join -> transitively via eidos_ast -> strings.eide
    {"jsonrpc":"2.0","id":24,"method":"textDocument/completion","params":{"textDocument":{"uri":uri},"position":{"line":4,"character":0}}},
    {"jsonrpc":"2.0","id":2,"method":"shutdown"},
    {"jsonrpc":"2.0","method":"exit"},
]
sys.stdout.write("".join(frame(m) for m in msgs))
PY

out="$("$LSP" < "$tmp/session.bin")"

pass=0; fail=0
want() {  # want <label> <needle>
  if printf '%s' "$out" | grep -qF -- "$2"; then pass=$((pass+1)); printf '  ok     %s\n' "$1"
  else fail=$((fail+1)); printf '  FAIL   %s — missing: %s\n' "$1" "$2"; fi
}
want "initialize advertises server"   '"name":"eidos-lsp"'
want "textDocumentSync capability"     '"textDocumentSync":1'
want "ILL-FORMED positioned at line 2" '"line":1'                       # 0-based
want "division diagnostic message"     "division '/' needs decimals"
want "UNSAFE located at the sink"      '"line":2'                       # runTool(u) on line 3
want "UNSAFE leak message"             'tainted data reaches'
want "SAFE clears diagnostics"         '"diagnostics":[]'
want "hover: hoverProvider capability" '"hoverProvider":true'
want "hover: closed-type domain"       'Approve | Deny'
want "hover: grant modifiers"          'cost 5 irreversible'
want "hover: variant of type"          'variant of type'
want "go-to-def: definitionProvider"   '"definitionProvider":true'
want "go-to-def: jumps to declaration" '"id":20,"result":{"uri":'
want "go-to-def: target line 0"        '"start":{"line":0'
want "cross-file: def -> module file"  '"id":21,"result":{"uri":'
want "cross-file: resolves stdlib"     'strings.eide'
want "hover: shows doc comment"        'Doubles its argument'
want "transitive: def via re-import"   '"id":23,"result":{"uri":'
want "completion: provider advertised" '"completionProvider":'
want "completion: returns items"       '"id":24,"result":{"isIncomplete":false,"items":[{'
want "completion: includes local fn"   '"label":"dbl"'

# every framed response MUST be well-formed JSON — a truncated/malformed message kills
# the client connection (catches the missing-brace class that substring checks miss)
if printf '%s' "$out" | "$ROOT/native-codegen/lsp-validate-json.py"; then
  pass=$((pass+1)); printf '  ok     %s\n' "all responses are well-formed JSON"
else
  fail=$((fail+1)); printf '  FAIL   %s\n' "some responses are malformed JSON"
fi

echo "== lsp: $pass passed, $fail failed =="
[ "$fail" -eq 0 ]
