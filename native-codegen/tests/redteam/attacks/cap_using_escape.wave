#! calling a capability not in the `using` attenuation set.
grant settle
grant refund
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) }
using settle { privileged { refund(c) } }
