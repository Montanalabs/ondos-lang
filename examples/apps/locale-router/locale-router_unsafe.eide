#! VULNERABLE locale-router — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant routeLocale

let raw = fetch<web>
privileged { routeLocale(raw) }  # tainted -> tool: REJECTED
