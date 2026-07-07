#! VULNERABLE formatter-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant formatCode

let raw = fetch<web>
privileged { formatCode(raw) }  # tainted -> tool: REJECTED
