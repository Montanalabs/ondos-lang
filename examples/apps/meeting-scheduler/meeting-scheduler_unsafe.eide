#! VULNERABLE meeting-scheduler — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant scheduleMeeting

let raw = fetch<web>
privileged { scheduleMeeting(raw) }  # tainted -> tool: REJECTED
