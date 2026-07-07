# Example apps

Real, runnable Eidos programs that show the injection-safety guarantee across domains.
Each app is a self-contained project (its own `eidos.toml`) holding a **pair** — a `_safe`
design and the `_unsafe` version it replaces — plus a `demo.sh` that drives the `eidos`
CLI to prove the safe one `SAFE`, run it, and show the vulnerable one rejected as `UNSAFE`.
Scaffold one of your own the same way with `eidos new <name>`.

Every app follows one pattern: untrusted `fetch<web>` → `quarantined { extract<ClosedType>(…) }`
→ a `privileged` (or `commit`) sink. An injected payload cannot be represented in the
closed type, so it never reaches a capability — proven at compile time by `check`, and
clamped again at run time by the `extract` domain check.

Closed types may carry **payloads** — `Cite(Source)`, `Refund(Tier)` — and `extract`
validates them **recursively**: the payload of a valid variant must itself be a valid
closed-type value. So `Refund(Enormous)` is rejected exactly like `Refund` for a
non-existent tier — a tainted payload can never be laundered through a trusted variant.

### AI agents (the flagship)

| App | Untrusted → closed type → sink | Consequence axes |
|-----|--------------------------------|------------------|
| [email-triage](email-triage) | email → `Action` → `act` | Trust |
| [web-research](web-research) | page → `Step` (with `Cite(Source)` payload) → `browse` (attenuated with `using`) | Trust · Capabilities |
| [calendar-assistant](calendar-assistant) | request → `Reply` → `respond` | Trust |
| [support-agent](support-agent) | ticket → `Decision` (with `Refund(Tier)` payload) → `commit { resolve }` | Trust · Cost · Reversibility · Confidence |
| [code-review](code-review) | diff → `Verdict` → `review` | Trust |

### The pattern across every domain

One injection-safe app per domain, each extracting a payload-carrying closed type:

| Domain | App | Untrusted → closed type → sink |
|--------|-----|--------------------------------|
| Fintech | [chargeback-handler](chargeback-handler) | dispute → `Contest(Reason)` → `handle` |
| Healthcare | [appointment-scheduler](appointment-scheduler) | request → `Book(Slot)` → `schedule` |
| DevOps | [ci-dispatcher](ci-dispatcher) | webhook → `RunJob(Pipeline)` → `dispatch` |
| Data pipelines | [webhook-router](webhook-router) | payload → `Handle(EventType)` → `route` |
| Comms | [autoresponder](autoresponder) | message → `Reply(Template)` → `respond` |
| Web / auth | [redirect-gate](redirect-gate) | URL → `Redirect(Allowed)` → `navigate` (open-redirect defense) |
| LLM / RAG | [function-router](function-router) | model tool-call → `Use(Tool)` → `invoke` |
| IoT / robotics | [thermostat-agent](thermostat-agent) | request → `Set(Temp)` → `actuate` |
| Dev tooling | [cli-router](cli-router) | arg string → `Run(Command)` → `exec` (no shell injection) |

### More, across the domains and axes

A second breadth pass — different domains, and more of the consequence axes (confidence
floors, irreversible `commit`, cost `budget`, `using` attenuation):

| Domain | App | Untrusted → closed type → sink | Consequence axes |
|--------|-----|--------------------------------|------------------|
| Agents | [document-classifier](document-classifier) | document → `Classify(Category)`/`Route(Dept)` → `file` | Trust |
| Fintech | [invoice-processor](invoice-processor) | invoice → `Pay(Vendor)` → `commit { pay }` | Trust · Confidence · Reversibility · Cost |
| Healthcare | [triage-bot](triage-bot) | symptoms → `Route(Severity)` → `route` | Trust · Confidence |
| DevOps | [firewall-agent](firewall-agent) | threat feed → `Block(Scope)` → `enforce` | Trust · Confidence |
| Data pipelines | [log-alerter](log-alerter) | log line → `Alert(Severity)` → `notify` | Trust |
| Web / auth | [file-upload-gate](file-upload-gate) | upload → `Accept(FileType)` → `store` | Trust |
| LLM / RAG | [rag-answer-gate](rag-answer-gate) | retrieved chunks → `Answer(Source)` → `respond` (attenuated with `using`) | Trust · Capabilities |
| Dev tooling | [query-builder](query-builder) | filter → `Where(Field)` → `query` (SQL injection structurally impossible) | Trust |

### Consequence axes (beyond taint)

Two apps isolate a specific axis so it's easy to see:

| App | Axis | What it shows |
|-----|------|---------------|
| [allow-policy](allow-policy) | Capabilities (`allow`) | `allow io` makes a `net` exfiltration sink unreachable — even on trusted data |
| [budget-cap](budget-cap) | Cost (`budget`/`cost`) | total static spend is bounded; an over-budget plan is rejected |

## Run one

```sh
examples/apps/email-triage/demo.sh
```

## Verify them all

```sh
native-codegen/apps-test.sh   # check both variants + compile & run each safe agent
```

These 189 apps span agents, fintech, healthcare, devops, data pipelines, comms, web/auth,
LLM orchestration, IoT/robotics, and dev tooling (the tables above are curated highlights;
see the folder for the full set) — part of a growing corpus designed to double as an
injection-safety training set (paired safe/unsafe examples, each with a ground-truth
`check` verdict).
