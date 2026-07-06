# Example apps

Real, runnable Eidos programs that show the injection-safety guarantee across domains.
Each app is a **pair** — a `_safe` design and the `_unsafe` version it replaces — plus a
`demo.sh` that proves the safe one `SAFE`, runs it, and shows the vulnerable one rejected
as `UNSAFE`.

Every app follows one pattern: untrusted `fetch<web>` → `quarantined { extract<ClosedType>(…) }`
→ a `privileged` (or `commit`) sink. An injected payload cannot be represented in the
closed type, so it never reaches a capability — proven at compile time by `check`, and
clamped again at run time by the `extract` domain check.

Closed types may carry **payloads** — `Cite(Source)`, `Refund(Tier)` — and `extract`
validates them **recursively**: the payload of a valid variant must itself be a valid
closed-type value. So `Refund(Enormous)` is rejected exactly like `Refund` for a
non-existent tier — a tainted payload can never be laundered through a trusted variant.

| App | Untrusted → closed type → sink | Consequence axes |
|-----|--------------------------------|------------------|
| [email-triage](email-triage) | email → `Action` → `act` | Trust |
| [web-research](web-research) | page → `Step` (with `Cite(Source)` payload) → `browse` (attenuated with `using`) | Trust · Capabilities |
| [calendar-assistant](calendar-assistant) | request → `Reply` → `respond` | Trust |
| [support-agent](support-agent) | ticket → `Decision` (with `Refund(Tier)` payload) → `commit { resolve }` | Trust · Cost · Reversibility · Confidence |
| [code-review](code-review) | diff → `Verdict` → `review` | Trust |

## Run one

```sh
examples/apps/email-triage/demo.sh
```

## Verify them all

```sh
native-codegen/apps-test.sh   # check both variants + compile & run each safe agent
```

These are the first apps of a broader set spanning agents, fintech, healthcare, devops,
data pipelines, comms, web/auth, LLM orchestration, IoT/robotics, and dev tooling —
designed to double as an injection-safety training corpus (paired safe/unsafe examples,
each with a ground-truth `check` verdict).
