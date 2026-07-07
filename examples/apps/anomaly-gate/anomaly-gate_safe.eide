#! Anomaly gate — untrusted a metric can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires gateAnomaly — the anomaly gate sink
#! @effect io
#! @confidence 70
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant gateAnomaly confidence 70

type AnomalyLevel = NormalA | Elevated | Spike
type Decision = GateAnom(AnomalyLevel) | Suppress

let raw = fetch<web>  # UNTRUSTED a metric — tainted
quarantined { let d = extract<Decision>(raw) confidence 70 }  # only a fixed Decision (payloads too) crosses
privileged { gateAnomaly(d) }  # act on the trusted decision only
