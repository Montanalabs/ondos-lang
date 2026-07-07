#! VULNERABLE dedup-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant resolveDup

let raw = fetch<web>
privileged { resolveDup(raw) }  # tainted -> tool: REJECTED
