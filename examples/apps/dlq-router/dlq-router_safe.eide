#! Dead-letter router — untrusted a failed message can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires routeDlq — the dead-letter router sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant routeDlq

type FailKind = Transient | Poison | SchemaF
type Decision = RouteDlq(FailKind) | DropDlq

let raw = fetch<web>  # UNTRUSTED a failed message — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { routeDlq(d) }  # act on the trusted decision only
