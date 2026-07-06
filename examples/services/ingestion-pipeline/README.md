# Data-ingestion pipeline

A **hybrid** injection-safe service — privilege **centralized** in one module, each feature
a **vertical slice** that co-locates its own trust boundary, and an injection-safe router.

```
main.eide           import router; route()
  router.eide       the route selector is UNTRUSTED -> extract<Endpoint> -> match -> slice
  validate.eide          feature slice: closed type + quarantined { extract } + using persist { commit }
  dispatch.eide          feature slice: closed type + quarantined { extract } + using publish { commit }
  capabilities.eide EVERY grant (the whole privileged surface) + the program budget
```

- **Capabilities (centralized):** `persist`, `publish` — all grants in one auditable file, each irreversible with a cost + confidence floor, bounded by `budget 100`.
- **Feature slices (co-located boundary):** each owns its closed type and attenuates to just its own capability via `using` — a slice literally cannot call another's sink.
- **Injection-safe routing:** the route itself is extracted into a closed `Endpoint` set, so a request can't dispatch itself to an arbitrary handler.

## Routes

| Route | Closed command | Sink |
|-------|----------------|------|
| `Validate` | `Validation = Accept(Schema) | Reject` | `persist` |
| `Dispatch` | `Routing = Forward(Topic) | Drop` | `publish` |

## Run the demo

```sh
examples/services/ingestion-pipeline/demo.sh
```

Proves `SAFE`, runs both routes, and rejects an injected route at the boundary (exit 3).
The `unsafe.eide` variant — which imports the centralized capabilities and calls a sink
with untrusted data directly — proves `UNSAFE`: the checker follows taint across modules.

## Files

- `capabilities.eide` — the centralized privileged surface (grants + budget).
- `validate.eide` / `dispatch.eide` — the feature slices. `router.eide` — injection-safe dispatch.
- `main.eide` — entry point · `unsafe.eide` — the negative example · `eidos.toml` — the manifest.
