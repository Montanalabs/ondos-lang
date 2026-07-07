# Telehealth intake router

Untrusted input is a chat intake; it can only ever become one of a fixed set of decisions over a
closed type, never a tool argument. An injected instruction cannot be represented in the
closed type, so it is rejected — proven at compile time by `check`, and clamped again at
run time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a chat intake
- **Closed type:** `type Decision = Assign(Specialty) | Escalate` where `Specialty` is closed
- **Sink / capability:** `grant route` → `privileged { route(d) }`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/telehealth-intake/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `telehealth-intake_safe.eide` — the correct design.
- `telehealth-intake_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
