#! Script runner — untrusted a task can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires runTask — the script runner sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant runTask

type Task = BackupT | SyncT | CleanT
type Decision = RunTask(Task) | RejectTask

let raw = fetch<web>  # UNTRUSTED a task — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
using runTask { privileged { runTask(d) } }  # act on the trusted decision only
