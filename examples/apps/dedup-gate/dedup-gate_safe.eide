#! Dedup gate — untrusted a record can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires resolveDup — the dedup gate sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant resolveDup

type RecordKind = Fresh | Update | Dup
type Decision = Keep(RecordKind) | Merge | Drop

let raw = fetch<web>  # UNTRUSTED a record — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { resolveDup(d) }  # act on the trusted decision only
