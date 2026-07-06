# Injection-safe guardrail with an `allow` policy

Beyond taint, this demonstrates the **Capabilities** axis via `allow` — an effect-kind policy.

- **Untrusted input:** `fetch<web>` — model output
- **Closed type:** `Action = Emit | Redact | Block`
- **Policy:** `grant publish : io` (an io-kind sink) + `allow io` — only `io`-kind effects are permitted program-wide.
- **Consequence axes:** Trust · Capabilities (`allow`)

The `_unsafe` variant grants a `net`-kind `exfiltrate` sink and routes the (already trusted)
action to it. Even though the data is trusted, `allow io` **forbids** any non-`io` effect, so
the checker rejects it — a whole class of effects (network exfiltration) is made unreachable.

## Run
```sh
examples/apps/allow-policy/demo.sh
```
