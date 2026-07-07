#! Tutoring agent — untrusted a student message can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires respondTutor — the tutoring agent sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant respondTutor

type Subject = MathSub | ScienceSub | HistorySub
type Decision = Teach(Subject) | Redirect

let raw = fetch<web>  # UNTRUSTED a student message — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { respondTutor(d) }  # act on the trusted decision only
