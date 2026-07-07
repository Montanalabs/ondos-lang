#! Cookie-consent gate — untrusted a preference can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires applyCookie — the cookie-consent gate sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant applyCookie

type CookieClass = Necessary | Analytics | Marketing
type Decision = SetConsent(CookieClass) | RejectCookie

let raw = fetch<web>  # UNTRUSTED a preference — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { applyCookie(d) }  # act on the trusted decision only
