#! Codegen gate — untrusted a spec can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires emitCode — the codegen gate sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant emitCode

type Lang = GoLang | RustLang | TsLang
type Decision = EmitLang(Lang) | RejectGen

let raw = fetch<web>  # UNTRUSTED a spec — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { emitCode(d) }  # act on the trusted decision only
