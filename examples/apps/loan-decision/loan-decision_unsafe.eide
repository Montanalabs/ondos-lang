#! VULNERABLE loan-decision — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant decide confidence 70

let raw = fetch<web>
privileged { decide(raw) }  # tainted -> tool: REJECTED
