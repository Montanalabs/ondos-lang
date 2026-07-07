#! Smart-home command — untrusted a voice or app command can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires actuate — the smart-home command sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant actuate

type Device = LightDev | FanDev | Speaker
type Decision = SetDevice(Device) | NoOp

let raw = fetch<web>  # UNTRUSTED a voice or app command — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { actuate(d) }  # act on the trusted decision only
