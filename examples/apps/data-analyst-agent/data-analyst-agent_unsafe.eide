#! VULNERABLE data-analyst-agent — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant runAnalysis

let raw = fetch<web>
privileged { runAnalysis(raw) }  # tainted -> tool: REJECTED
