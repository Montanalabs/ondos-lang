# Injection-safe calendar assistant

Untrusted input is a meeting request; it can only ever become one of a fixed set of actions,
never a tool argument. An injected instruction cannot be represented in the closed
type, so it is rejected — proven at compile time by `check`, and clamped again at run
time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a meeting request
- **Closed type:** `Reply = Accept | Decline | Propose`
- **Sink / capability:** `grant respond` → `respond(reply)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/calendar-assistant/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `calendar-assistant_safe.eide` — the correct design.
- `calendar-assistant_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
