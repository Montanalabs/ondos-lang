#! VULNERABLE ev-charger — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant charge

let raw = fetch<web>
privileged { charge(raw) }  # tainted -> tool: REJECTED
