#! VULNERABLE ach-return-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant handleReturn

let raw = fetch<web>
privileged { handleReturn(raw) }  # tainted -> tool: REJECTED
