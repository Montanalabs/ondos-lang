#! Medication-interaction checker — untrusted a medication list can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires advise — the medication-interaction checker sink
#! @effect io
#! @confidence 70
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant advise confidence 70

type Level = Minor | Moderate | Severe
type Decision = Warn(Level) | Block | AllowCombo

let raw = fetch<web>  # UNTRUSTED a medication list — tainted
quarantined { let d = extract<Decision>(raw) confidence 70 }  # only a fixed Decision (payloads too) crosses
privileged { advise(d) }  # act on the trusted decision only
