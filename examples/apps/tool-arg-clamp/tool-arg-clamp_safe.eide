#! Tool-argument clamp — untrusted model JSON can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires callTool — the tool-argument clamp sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant callTool

type Fn = Lookup | Create | Remove
type Decision = CallFn(Fn) | Reject

let raw = fetch<web>  # UNTRUSTED model JSON — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { callTool(d) }  # act on the trusted decision only
