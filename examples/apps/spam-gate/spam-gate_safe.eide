#! Spam-classifier gate — untrusted an email can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires classify — the spam-classifier gate sink
#! @effect io
#! @confidence 70
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant classify confidence 70

type MailBucket = Ham | Promo | Spam
type Decision = Deliver(MailBucket) | Quarantine | Block

let raw = fetch<web>  # UNTRUSTED an email — tainted
quarantined { let d = extract<Decision>(raw) confidence 70 }  # only a fixed Decision (payloads too) crosses
privileged { classify(d) }  # act on the trusted decision only
