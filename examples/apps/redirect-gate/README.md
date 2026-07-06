# Redirect-safety gate

Untrusted input is a redirect URL; it can only ever become one of a fixed set of commands,
never a tool argument. An injected instruction cannot be represented in the closed
type, so it is rejected — proven at compile time by `check`, and clamped again at run
time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a redirect URL
- **Closed type:** `type Allowed = Home | Docs | Dashboard`, then `type Nav = Redirect(Allowed) | Block` (a payload-carrying variant — the payload is closed too)
- **Sink / capability:** `grant navigate` → `navigate(nav)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/redirect-gate/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `redirect-gate_safe.eide` — the correct design.
- `redirect-gate_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
