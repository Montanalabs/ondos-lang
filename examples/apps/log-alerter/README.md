# Log-parser alerting

Untrusted input is a log line; it can only become an alert over a closed `Severity`, never a tool argument. A crafted log line cannot smuggle an instruction past the boundary.

- **Untrusted input:** `fetch<web>` — a log line
- **Closed type:** `type Severity = Info | Warning | Error | Fatal`, then `type Decision = Alert(Severity) | Ignore`
- **Sink / capability:** `grant notify` → `notify(d)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/log-alerter/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `log-alerter_safe.eide` — the correct design.
- `log-alerter_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
