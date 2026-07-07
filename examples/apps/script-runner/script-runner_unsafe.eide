#! VULNERABLE script-runner — feeds the untrusted input straight to the tool, no extraction.
#! check -> UNSAFE: tainted data cannot reach a capability.
grant runTask

let raw = fetch<web>
using runTask { privileged { runTask(raw) } }  # tainted -> tool: REJECTED
