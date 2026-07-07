#! VULNERABLE partition-router — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant routePart

let raw = fetch<web>
privileged { routePart(raw) }  # tainted -> tool: REJECTED
