# Trust & safety service

A **hybrid** injection-safe service — the architecture recommended for real Eidos apps:
privilege **centralized** in one module, each feature a **vertical slice** that co-locates
its own trust boundary, and an injection-safe router.

```
main.eide           import router; route()
  router.eide       the route selector is UNTRUSTED -> extract<Endpoint> -> match -> slice
  moderation.eide          feature slice: closed type + quarantined { extract } + using enforce { commit }
  appeals.eide          feature slice: closed type + quarantined { extract } + using restore { commit }
  capabilities.eide EVERY grant (the whole privileged surface) + the program budget
```

- **Capabilities (centralized):** `enforce`, `restore` — all grants in one auditable file, each irreversible with a cost + confidence floor, bounded by `budget 100`.
- **Feature slices (co-located boundary):** each owns its closed type and attenuates to just its own capability via `using` — a slice literally cannot call another's sink (the checker rejects it).
- **Injection-safe routing:** the route itself is extracted into a closed `Endpoint` set, so a request can't dispatch itself to an arbitrary handler.

## Routes

| Route | Closed command | Sink |
|-------|----------------|------|
| `Moderation` | `Verdict = Delete | Warn | Ban(Duration)` | `enforce` |
| `Appeals` | `AppealCmd = Resolve(Outcome) | Defer` | `restore` |

## Run the demo

```sh
examples/services/moderation-service/demo.sh
```

Proves `SAFE`, runs both routes, and rejects an injected route at the boundary (exit 3).
The `unsafe.eide` variant — which imports the centralized capabilities and calls a sink
with untrusted data directly — proves `UNSAFE`: the checker follows taint **across
modules**, so neither layering nor centralizing can hide misuse from it.

## Files

- `capabilities.eide` — the centralized privileged surface (grants + budget).
- `moderation.eide` / `appeals.eide` — the feature slices (each a self-contained trust boundary).
- `router.eide` — injection-safe dispatch (extracts the untrusted route).
- `main.eide` — entry point · `unsafe.eide` — the negative example · `eidos.toml` — the manifest.
