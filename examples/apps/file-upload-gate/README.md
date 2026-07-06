# File-upload processor

Untrusted input is an upload; it can only become an `Accept` over a closed `FileType` or a `Reject`, never a path or a command. A crafted filename cannot inject a path or an effect.

- **Untrusted input:** `fetch<web>` — an upload
- **Closed type:** `type FileType = Pdf | Png | Docx | Csv`, then `type Decision = Accept(FileType) | Reject`
- **Sink / capability:** `grant store` → `store(d)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/file-upload-gate/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `file-upload-gate_safe.eide` — the correct design.
- `file-upload-gate_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
