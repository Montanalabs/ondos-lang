# Injection-safe web-research agent

Untrusted input is a fetched web page; it can only ever become one of a fixed set of actions,
never a tool argument. An injected instruction cannot be represented in the closed
type, so it is rejected — proven at compile time by `check`, and clamped again at run
time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a fetched web page
- **Closed type:** `Source = Wikipedia | Arxiv | Docs`, then `Step = Summarize | Cite(Source) | Stop` (a **payload-carrying** variant — the cited source is itself closed)
- **Sink / capability:** `grant browse`, attenuated with `using browse { … }`
- **Consequence axes:** Trust · Capabilities

## Run the demo

```sh
examples/apps/web-research/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `web-research_safe.eide` — the correct design.
- `web-research_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
