#! VULNERABLE statement-categorizer — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant tag

let raw = fetch<web>
privileged { tag(raw) }  # tainted -> tool: REJECTED
