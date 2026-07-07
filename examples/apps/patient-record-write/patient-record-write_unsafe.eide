#! VULNERABLE patient-record-write — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant writeRecord irreversible

let raw = fetch<web>
commit { writeRecord(raw) }  # tainted -> tool: REJECTED
