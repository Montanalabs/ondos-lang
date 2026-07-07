#! Partition router — untrusted a message can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires routePart — the partition router sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant routePart

type Shard = ShardA | ShardB | ShardC
type Decision = Route(Shard) | Drop

let raw = fetch<web>  # UNTRUSTED a message — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { routePart(d) }  # act on the trusted decision only
