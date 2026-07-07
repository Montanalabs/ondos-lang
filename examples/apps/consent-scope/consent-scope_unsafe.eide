#! VULNERABLE consent-scope — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant applyConsent

let raw = fetch<web>
using applyConsent { privileged { applyConsent(raw) } }  # tainted -> tool: REJECTED
