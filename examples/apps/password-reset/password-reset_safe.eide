#! Password-reset flow — untrusted a token input can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires reset — the password-reset flow sink
#! @effect io
#! @confidence 80
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant reset confidence 80

type ResetMethod = ByEmail | BySms | ByTotp
type Decision = Reset(ResetMethod) | Deny

let raw = fetch<web>  # UNTRUSTED a token input — tainted
quarantined { let d = extract<Decision>(raw) confidence 80 }  # only a fixed Decision (payloads too) crosses
privileged { reset(d) }  # act on the trusted decision only
