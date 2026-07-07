#! VULNERABLE feed-moderator — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant moderate confidence 70

let raw = fetch<web>
privileged { moderate(raw) }  # tainted -> tool: REJECTED
