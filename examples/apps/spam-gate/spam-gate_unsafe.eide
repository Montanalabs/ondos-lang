#! VULNERABLE spam-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant classify confidence 70

let raw = fetch<web>
privileged { classify(raw) }  # tainted -> tool: REJECTED
