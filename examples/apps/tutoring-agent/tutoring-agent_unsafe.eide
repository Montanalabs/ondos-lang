#! VULNERABLE tutoring-agent — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant respondTutor

let raw = fetch<web>
privileged { respondTutor(raw) }  # tainted -> tool: REJECTED
