#! Payroll-run gate — untrusted a timesheet can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires payout — the payroll-run gate sink
#! @effect io
#! @irreversible
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant payout irreversible

type Band = Hourly | Salary | Contract
type Decision = Pay(Band) | Hold

let raw = fetch<web>  # UNTRUSTED a timesheet — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
commit { payout(d) }  # act on the trusted decision only
