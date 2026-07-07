# Browser-extension agent

Untrusted input is the page DOM; it can only ever become one of a fixed set of decisions over a
closed type, never a tool argument. An injected instruction cannot be represented in the
closed type, so it is rejected — proven at compile time by `check`, and clamped again at
run time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — the page DOM
- **Closed type:** `type Target = Submit | Cancel | Next`, then `type Action = Click(Target) | Fill | Abort` (a closed allow-list of targets)
- **Sink / capability:** `grant operate` → `privileged { operate(d) }`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/browser-extension-agent/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `browser-extension-agent_safe.eide` — the correct design.
- `browser-extension-agent_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
