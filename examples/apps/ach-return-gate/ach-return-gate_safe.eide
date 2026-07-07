#! ACH return gate — untrusted a return notice can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires handleReturn — the ach return gate sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant handleReturn

type Code = Nsf | AccountClosed | Invalid
type Decision = Return(Code) | AcceptReturn

let raw = fetch<web>  # UNTRUSTED a return notice — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { handleReturn(d) }  # act on the trusted decision only
