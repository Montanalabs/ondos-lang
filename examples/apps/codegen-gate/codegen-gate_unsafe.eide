#! VULNERABLE codegen-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant emitCode

let raw = fetch<web>
privileged { emitCode(raw) }  # tainted -> tool: REJECTED
