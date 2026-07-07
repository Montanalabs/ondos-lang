#! VULNERABLE anomaly-gate — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant gateAnomaly confidence 70

let raw = fetch<web>
privileged { gateAnomaly(raw) }  # tainted -> tool: REJECTED
