# RAG answer gate

Retrieved chunks are untrusted (indirect prompt injection). They can only become an answer that cites a `Source` from a closed set, never a tool call. The `respond` capability is attenuated with `using` (least authority), so this block holds exactly that one power.

- **Untrusted input:** `fetch<web>` — retrieved chunks
- **Closed type:** `type Source = Docs | Wiki | Paper`, then `type Action = Answer(Source) | Refuse`
- **Sink / capability:** `grant respond` → `using respond { privileged { respond(a) } }`
- **Consequence axes:** Trust, Capabilities

## Run the demo

```sh
examples/apps/rag-answer-gate/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `rag-answer-gate_safe.eide` — the correct design.
- `rag-answer-gate_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
