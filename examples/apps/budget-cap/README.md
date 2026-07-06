# Injection-safe batch under a cost `budget`

Beyond taint, this demonstrates the **Cost** axis via `budget` + per-effect `cost`.

- **Untrusted input:** `fetch<web>` — a stream of refund requests
- **Closed type:** `Decision = Small | Large | Deny`
- **Cost:** `grant refund cost 30` + `budget 100` — total static spend is bounded.
- **Consequence axes:** Trust · Cost (`budget`/`cost`)

The safe program runs a fixed plan of three refunds (3 × 30 = 90 ≤ 100). The `_unsafe`
variant runs the same three under a `budget 80` — the total (90) exceeds the cap, so the
checker rejects the over-spend. (A costed effect inside a loop is also rejected — the
checker only permits statically-bounded spend, so there is no runaway.)

## Run
```sh
examples/apps/budget-cap/demo.sh
```
