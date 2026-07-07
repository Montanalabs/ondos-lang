#! Segment broadcaster — untrusted a campaign can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires sendCampaign — the segment broadcaster sink
#! @effect io
#! @irreversible
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant sendCampaign irreversible

type Audience = Trial | Paid | Churned
type Decision = SendSeg(Audience) | HoldSeg

let raw = fetch<web>  # UNTRUSTED a campaign — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
commit { sendCampaign(d) }  # act on the trusted decision only
