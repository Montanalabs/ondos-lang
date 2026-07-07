#! KYC verification gate — untrusted an identity document can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires verify — the kyc verification gate sink
#! @effect io
#! @confidence 80
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant verify confidence 80

type Level = Basic | Enhanced | Full
type Decision = Verify(Level) | Reject

let raw = fetch<web>  # UNTRUSTED an identity document — tainted
quarantined { let d = extract<Decision>(raw) confidence 80 }  # only a fixed Decision (payloads too) crosses
privileged { verify(d) }  # act on the trusted decision only
