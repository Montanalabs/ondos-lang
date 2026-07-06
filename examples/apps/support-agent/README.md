# Injection-safe customer-support agent

Untrusted input is a support ticket; it can only ever become one of a fixed set of actions,
never a tool argument. An injected instruction cannot be represented in the closed
type, so it is rejected — proven at compile time by `check`, and clamped again at run
time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a support ticket
- **Closed type:** `Tier = Small | Medium | Large`, then `Decision = Refund(Tier) | ReplyTemplate | Escalate` (the refund **payload** is a bounded Tier, never a free-form amount)
- **Sink / capability:** `grant resolve cost 20 irreversible` → `commit { resolve(decision) }` under `budget 100` with a `confidence 80` floor
- **Consequence axes:** Trust · Cost · Reversibility · Confidence

## Run the demo

```sh
examples/apps/support-agent/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `support-agent_safe.eide` — the correct design.
- `support-agent_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
