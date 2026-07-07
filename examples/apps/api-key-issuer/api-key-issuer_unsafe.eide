#! VULNERABLE api-key-issuer — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant issueKey

let raw = fetch<web>
using issueKey { privileged { issueKey(raw) } }  # tainted -> tool: REJECTED
