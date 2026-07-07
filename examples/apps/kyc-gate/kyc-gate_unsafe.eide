#! VULNERABLE kyc-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant verify confidence 80

let raw = fetch<web>
privileged { verify(raw) }  # tainted -> tool: REJECTED
