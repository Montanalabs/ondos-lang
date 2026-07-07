#! VULNERABLE backfill-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant backfill irreversible

let raw = fetch<web>
commit { backfill(raw) }  # tainted -> tool: REJECTED
