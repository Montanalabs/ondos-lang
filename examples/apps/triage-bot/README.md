# Triage bot

Untrusted input is symptom text; it can only become a routing decision over a closed `Severity`, never a tool argument. Auto-routing requires clearing a `confidence` floor — low-confidence input falls through to a human via `Escalate`.

- **Untrusted input:** `fetch<web>` — symptom text
- **Closed type:** `type Severity = Low | Medium | High | Critical`, then `type Decision = Route(Severity) | Escalate`
- **Sink / capability:** `grant route confidence 70` → `route(d)`
- **Consequence axes:** Trust, Confidence

## Run the demo

```sh
examples/apps/triage-bot/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `triage-bot_safe.eide` — the correct design.
- `triage-bot_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
