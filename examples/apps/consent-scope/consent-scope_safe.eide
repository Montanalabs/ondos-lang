#! Consent-scope broker — untrusted a consent form can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires applyConsent — the consent-scope broker sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant applyConsent

type ConsentScope = Treatment | ResearchC | Sharing
type Decision = GrantConsent(ConsentScope) | Revoke

let raw = fetch<web>  # UNTRUSTED a consent form — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
using applyConsent { privileged { applyConsent(d) } }  # act on the trusted decision only
