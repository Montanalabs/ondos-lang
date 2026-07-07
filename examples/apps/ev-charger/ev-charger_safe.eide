#! EV-charging controller — untrusted a schedule can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires charge — the ev-charging controller sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant charge

type Rate = Trickle | Standard | Fast
type Decision = Charge(Rate) | Pause

let raw = fetch<web>  # UNTRUSTED a schedule — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { charge(d) }  # act on the trusted decision only
