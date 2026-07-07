#! VULNERABLE tool-arg-clamp — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant callTool

let raw = fetch<web>
privileged { callTool(raw) }  # tainted -> tool: REJECTED
