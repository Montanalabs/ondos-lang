#! Prescription order — untrusted a clinical note can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires prescribe — the prescription order sink
#! @effect io
#! @confidence 80
#! @irreversible
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant prescribe irreversible confidence 80

type Drug = Insulin | Metformin | Lisinopril
type Decision = Prescribe(Drug) | Refer | Deny

let raw = fetch<web>  # UNTRUSTED a clinical note — tainted
quarantined { let d = extract<Decision>(raw) confidence 80 }  # only a fixed Decision (payloads too) crosses
commit { prescribe(d) }  # act on the trusted decision only
