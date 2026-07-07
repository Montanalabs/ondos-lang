#! VULNERABLE dlq-router — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant routeDlq

let raw = fetch<web>
privileged { routeDlq(raw) }  # tainted -> tool: REJECTED
