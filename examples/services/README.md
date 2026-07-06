# Layered services

Complete, injection-safe services structured the way a real backend is — **routes →
handler → service → repository** across separate modules — each exercising the full
consequence stack (**Trust · Cost · Reversibility · Confidence**) over a payload-carrying
closed type. Where [`examples/apps`](../apps) shows the pattern in a single file, these
show it holds when an app is split into layers.

| Service | Domain | Closed command | T3 stack |
|---------|--------|----------------|----------|
| [payment-gate](payment-gate) | payments | `Approve(Tier) \| Review \| Deny` | `commit` settle · `budget 100`, `cost 10` · confidence 80 ≥ 70 |
| [deploy-gate](deploy-gate) | devops | `Deploy(Env) \| Rollback \| Skip` | `commit` release · `budget 100`, `cost 20` · confidence 70 ≥ 60 |
| [moderation-service](moderation-service) | comms | `Delete \| Warn \| Ban(Duration)` | `commit` enforce · `budget 100`, `cost 5` · confidence 60 ≥ 50 |

## The architecture (same in each)

```
main.eide         entry: let request = fetch<web>   (UNTRUSTED) -> route(request)
  routes.eide     dispatch the request to a handler
  handler.eide    THE trust boundary: quarantined { extract<T>(request) confidence N }
  service.eide    business logic under a program `budget`
  repository.eide the irreversible sink: commit { <effect>(decision) }, cost + confidence floor
  types.eide      the closed command set (payload closed too)
```

Untrusted data enters at `main`, and the **only** place it can become trusted is the
`extract` inside `handler`. From there a trusted, closed-type value flows down through the
service to the repository's irreversible sink. The amount/tier/duration payload is itself
a closed set, so a request can't smuggle an arbitrary value.

## Why this needs a cross-module checker

Each service ships an `unsafe.eide` that **imports the real `repository`** and calls its
sink with untrusted data directly — skipping the boundary. It proves `UNSAFE` because the
checker resolves imports and follows taint **across module boundaries**: layering an app
cannot hide a sink from analysis. (A checker that only read the entry file would call this
SAFE — the bug this design specifically prevents.)

## Run one

```sh
examples/services/payment-gate/demo.sh
```

## Verify them all

```sh
native-codegen/services-test.sh   # each: main SAFE, unsafe UNSAFE, benign runs, injection rejected
```
