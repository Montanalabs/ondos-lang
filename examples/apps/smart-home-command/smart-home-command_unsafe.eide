#! VULNERABLE smart-home-command — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant actuate

let raw = fetch<web>
privileged { actuate(raw) }  # tainted -> tool: REJECTED
