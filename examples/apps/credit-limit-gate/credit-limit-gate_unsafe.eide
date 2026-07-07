#! VULNERABLE credit-limit-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant adjust confidence 70

let raw = fetch<web>
privileged { adjust(raw) }  # tainted -> tool: REJECTED
