# Payment approval gate

A **layered** injection-safe service — the same architecture a real backend uses,
proven injection-safe across every module.

```
main.eide        entry: fetch<web> (UNTRUSTED) -> route
  routes.eide    dispatch the request to a handler
  handler.eide   THE trust boundary: quarantined { extract<Decision> confidence 80 }
  service.eide   business logic under budget 100
  repository.eide the irreversible sink: commit { settle(...) }, cost 10, confidence 70
  types.eide     the closed command set: Decision (payload Tier)
```

- **Untrusted input:** `fetch<web>` — payment request
- **Closed type:** `Decision = Approve(Tier) | Review | Deny` (payload `Tier = Small | Medium | Large`)
- **Consequence axes:** Trust · Cost (`budget 100`, `cost 10`) · Reversibility (`commit`) · Confidence (extract `80` ≥ sink `70`)

## Run the demo

```sh
examples/services/payment-gate/demo.sh
```

The layered app proves `SAFE`, runs on a benign input, and rejects an injection payload
at the boundary (exit 3). The vulnerable variant — which imports the real
`repository` and calls its sink with untrusted data — proves `UNSAFE`: the checker
follows taint **across module boundaries**, so layering cannot hide a sink from it.

## Files

- `main.eide` / `routes.eide` / `handler.eide` / `service.eide` / `repository.eide` / `types.eide` — the layers.
- `unsafe.eide` — the vulnerable variant (the negative example).
- `eidos.toml` — the project manifest.
