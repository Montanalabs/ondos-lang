#! Patient-record write — untrusted an intake form can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires writeRecord — the patient-record write sink
#! @effect io
#! @irreversible
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant writeRecord irreversible

type Field = Allergy | History | Medication
type Decision = Update(Field) | Reject

let raw = fetch<web>  # UNTRUSTED an intake form — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
commit { writeRecord(d) }  # act on the trusted decision only
