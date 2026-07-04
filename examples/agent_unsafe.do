# agent_unsafe.do — the SAME agent, but VULNERABLE: it feeds untrusted content
# straight into the tool with no extraction. This is the classic prompt-injection
# bug. Eidos REJECTS it at compile time — tainted data cannot reach a capability.
grant runTool
let untrusted = fetch<web>
privileged { runTool(untrusted) }                # <-- tainted -> tool: REJECTED
