# Data-quality gate

Untrusted input is a batch; it can only ever become one of a fixed set of decisions over a
closed type, never a tool argument. An injected instruction cannot be represented in the
closed type, so it is rejected — proven at compile time by `check`, and clamped again at
run time by the `extract` domain check.

- **Untrusted input:** `fetch<web>` — a batch
- **Closed type:** `type Decision = GateQual(QualityTier) | Quarantine` where `QualityTier` is closed
- **Sink / capability:** `grant gateQuality confidence 70` → `privileged { gateQuality(d) }`
- **Consequence axes:** Trust, Confidence

## Run the demo

```sh
examples/apps/quality-gate/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `quality-gate_safe.eide` — the correct design.
- `quality-gate_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
