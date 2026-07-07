#! Loan-decision assistant — untrusted a loan application can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires decide — the loan-decision assistant sink
#! @effect io
#! @confidence 70
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant decide confidence 70

type Tier = Standard | Premium | Subprime
type Decision = Approve(Tier) | Deny | Manual

let raw = fetch<web>  # UNTRUSTED a loan application — tainted
quarantined { let d = extract<Decision>(raw) confidence 70 }  # only a fixed Decision (payloads too) crosses
privileged { decide(d) }  # act on the trusted decision only
