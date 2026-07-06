# Firewall-rule agent

Untrusted input is a threat feed; it can only become an enforcement action over a closed `Scope`, never a raw rule. Auto-blocking requires clearing a `confidence` floor — a low-confidence signal only gets `Log`ged.

- **Untrusted input:** `fetch<web>` — a threat feed
- **Closed type:** `type Scope = External | Internal | Guest`, then `type Decision = Block(Scope) | AllowTraffic | Log`
- **Sink / capability:** `grant enforce confidence 75` → `enforce(d)`
- **Consequence axes:** Trust, Confidence

## Run the demo

```sh
examples/apps/firewall-agent/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `firewall-agent_safe.eide` — the correct design.
- `firewall-agent_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
