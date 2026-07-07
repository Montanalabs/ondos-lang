#! VULNERABLE oncall-agent — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant respondOncall confidence 70

let raw = fetch<web>
privileged { respondOncall(raw) }  # tainted -> tool: REJECTED
