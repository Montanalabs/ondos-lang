#! Feed moderation — untrusted a UGC item can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires moderate — the feed moderation sink
#! @effect io
#! @confidence 70
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant moderate confidence 70

type Item = Post | Comment | Media
type Decision = Publish(Item) | Hold | Reject

let raw = fetch<web>  # UNTRUSTED a UGC item — tainted
quarantined { let d = extract<Decision>(raw) confidence 70 }  # only a fixed Decision (payloads too) crosses
privileged { moderate(d) }  # act on the trusted decision only
