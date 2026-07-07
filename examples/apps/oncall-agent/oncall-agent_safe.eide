#! On-call agent — untrusted a pager message can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires respondOncall — the on-call agent sink
#! @effect io
#! @confidence 70
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant respondOncall confidence 70

type OncallAct = AckO | Investigate | EscalateO
type Decision = Respond(OncallAct) | Snooze

let raw = fetch<web>  # UNTRUSTED a pager message — tainted
quarantined { let d = extract<Decision>(raw) confidence 70 }  # only a fixed Decision (payloads too) crosses
privileged { respondOncall(d) }  # act on the trusted decision only
