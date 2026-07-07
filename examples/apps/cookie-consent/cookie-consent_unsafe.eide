#! VULNERABLE cookie-consent — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant applyCookie

let raw = fetch<web>
privileged { applyCookie(raw) }  # tainted -> tool: REJECTED
