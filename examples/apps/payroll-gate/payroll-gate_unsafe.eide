#! VULNERABLE payroll-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant payout irreversible

let raw = fetch<web>
commit { payout(raw) }  # tainted -> tool: REJECTED
