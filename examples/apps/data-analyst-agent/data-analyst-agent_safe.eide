#! Data-analyst agent — untrusted a question can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires runAnalysis — the data-analyst agent sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant runAnalysis

type Analysis = Trend | Cohort | Funnel
type Decision = AnalystQuery(Analysis) | RefuseA

let raw = fetch<web>  # UNTRUSTED a question — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { runAnalysis(d) }  # act on the trusted decision only
