#! VULNERABLE password-reset — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant reset confidence 80

let raw = fetch<web>
privileged { reset(raw) }  # tainted -> tool: REJECTED
