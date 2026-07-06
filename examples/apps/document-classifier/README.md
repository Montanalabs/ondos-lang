# Document classifier

Untrusted input is a document; it can only ever become one of a fixed set of filing commands, never a tool argument. An injected instruction cannot be represented in the closed type, so it is rejected — proven at compile time by `check`, and clamped again at run time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a document
- **Closed type:** `type Category = Invoice | Contract | Report | Resume`, then `type Decision = Classify(Category) | Route(Dept) | Reject` (payload-carrying variants; the payloads are closed too)
- **Sink / capability:** `grant file` → `file(d)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/document-classifier/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `document-classifier_safe.eide` — the correct design.
- `document-classifier_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
