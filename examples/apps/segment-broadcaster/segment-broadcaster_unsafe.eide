#! VULNERABLE segment-broadcaster — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant sendCampaign irreversible

let raw = fetch<web>
commit { sendCampaign(raw) }  # tainted -> tool: REJECTED
