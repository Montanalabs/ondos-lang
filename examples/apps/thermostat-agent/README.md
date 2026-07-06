# Thermostat agent

Untrusted input is a thermostat request; it can only ever become one of a fixed set of commands,
never a tool argument. An injected instruction cannot be represented in the closed
type, so it is rejected — proven at compile time by `check`, and clamped again at run
time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a thermostat request
- **Closed type:** `type Temp = Cool | Comfort | Warm`, then `type Cmd = Set(Temp) | NoOp` (a payload-carrying variant — the payload is closed too)
- **Sink / capability:** `grant actuate` → `actuate(cmd)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/thermostat-agent/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `thermostat-agent_safe.eide` — the correct design.
- `thermostat-agent_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
