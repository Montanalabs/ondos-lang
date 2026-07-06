# Deployment approval gate

A **layered** injection-safe service — the same architecture a real backend uses,
proven injection-safe across every module.

```
main.eide        entry: fetch<web> (UNTRUSTED) -> route
  routes.eide    dispatch the request to a handler
  handler.eide   THE trust boundary: quarantined { extract<Action> confidence 70 }
  service.eide   business logic under budget 100
  repository.eide the irreversible sink: commit { release(...) }, cost 20, confidence 60
  types.eide     the closed command set: Action (payload Env)
```

- **Untrusted input:** `fetch<web>` — deploy request
- **Closed type:** `Action = Deploy(Env) | Rollback | Skip` (payload `Env = Staging | Prod`)
- **Consequence axes:** Trust · Cost (`budget 100`, `cost 20`) · Reversibility (`commit`) · Confidence (extract `70` ≥ sink `60`)

## Run the demo

```sh
examples/services/deploy-gate/demo.sh
```

The layered app proves `SAFE`, runs on a benign input, and rejects an injection payload
at the boundary (exit 3). The vulnerable variant — which imports the real
`repository` and calls its sink with untrusted data — proves `UNSAFE`: the checker
follows taint **across module boundaries**, so layering cannot hide a sink from it.

## Files

- `main.eide` / `routes.eide` / `handler.eide` / `service.eide` / `repository.eide` / `types.eide` — the layers.
- `unsafe.eide` — the vulnerable variant (the negative example).
- `eidos.toml` — the project manifest.
