# Hybrid services

Complete, injection-safe services in the architecture recommended for real Eidos apps —
a **hybrid** of two ideas:

- **Centralize privilege.** One `capabilities.eide` per app holds *every* `grant` — the
  whole privileged surface in a single auditable file, plus the program `budget`.
- **Co-locate each trust boundary.** Every feature is a self-contained **vertical slice**
  (`payments.eide`, `refunds.eide`, …) that owns its closed type, its `extract` boundary,
  and its sink call — so one feature's whole taint → trust → effect story is one file. Each
  slice **attenuates** to just its own capability via `using`, so it literally cannot call
  another's sink.

Even routing is injection-safe: the untrusted route selector is extracted into a closed
`Endpoint` set, so a request can't dispatch itself to an arbitrary handler.

| Service | Domain | Features (vertical slices) | T3 stack |
|---------|--------|----------------------------|----------|
| [payment-gate](payment-gate) | payments | payments · refunds | `commit`, `budget`/`cost`, confidence, `using` |
| [deploy-gate](deploy-gate) | devops | deploys · rollbacks | `commit`, `budget`/`cost`, confidence, `using` |
| [moderation-service](moderation-service) | trust & safety | moderation · appeals | `commit`, `budget`/`cost`, confidence, `using` |
| [clinical-service](clinical-service) | healthcare | prescriptions · labs | `commit`, `budget`/`cost`, confidence, `using` |
| [agent-runtime](agent-runtime) | LLM / RAG | tool-calls · rag-answers | `commit`, `budget`/`cost`, confidence, `using` |
| [home-automation](home-automation) | IoT | doors · climate | `commit`, `budget`/`cost`, confidence, `using` |
| [api-gateway](api-gateway) | web / auth | auth · gateway | `commit`, `budget`/`cost`, confidence, `using` |
| [ingestion-pipeline](ingestion-pipeline) | data pipelines | validate · dispatch | `commit`, `budget`/`cost`, confidence, `using` |
| [notification-service](notification-service) | comms | send · subscribe | `commit`, `budget`/`cost`, confidence, `using` |
| [plugin-broker](plugin-broker) | dev tooling | install · run | `commit`, `budget`/`cost`, confidence, `using` |

## The shape (same in each)

```
main.eide           import router; route()
  router.eide       route selector is UNTRUSTED -> extract<Endpoint> -> match -> slice
  <feature>.eide    a vertical slice: closed type + quarantined { extract } + using <cap> { commit { <cap>(...) } }
  ...               one slice per feature
  capabilities.eide EVERY grant (the privileged surface) + budget
```

## Why "centralize + co-locate" beats pure layering

Pure horizontal layering (routes → handler → service → repository) scatters one feature's
trust story across four files. The hybrid keeps each feature's boundary in one place
(easy to audit "is *this* command injection-safe?") while concentrating privilege in one
place (easy to audit "what can this app *do*?"). It also plays to Eidos's grain: the unit
of safety **is** a vertical slice (untrusted → extract → closed type → sink).

## Cross-module soundness

Each service ships an `unsafe.eide` that imports the centralized `capabilities` and calls
a sink with untrusted data directly. It proves `UNSAFE` because the checker resolves
imports and follows taint **across module boundaries** — so splitting an app into slices
(or centralizing its capabilities) can never hide a sink from analysis.

## Run one / verify all

```sh
examples/services/payment-gate/demo.sh
native-codegen/services-test.sh   # each: main SAFE, unsafe UNSAFE, both routes run, bad route rejected
```
