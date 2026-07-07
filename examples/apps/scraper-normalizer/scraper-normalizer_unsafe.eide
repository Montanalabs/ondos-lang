#! VULNERABLE scraper-normalizer — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant persist

let raw = fetch<web>
privileged { persist(raw) }  # tainted -> tool: REJECTED
