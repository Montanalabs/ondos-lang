#! VULNERABLE prescription-order — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant prescribe irreversible confidence 80

let raw = fetch<web>
commit { prescribe(raw) }  # tainted -> tool: REJECTED
