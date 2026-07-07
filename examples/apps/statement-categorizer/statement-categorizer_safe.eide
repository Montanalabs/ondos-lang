#! Statement categorizer — untrusted a bank line can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires tag — the statement categorizer sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant tag

type Bucket = Income | Expense | Transfer
type Decision = Categorize(Bucket) | Skip

let raw = fetch<web>  # UNTRUSTED a bank line — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { tag(d) }  # act on the trusted decision only
