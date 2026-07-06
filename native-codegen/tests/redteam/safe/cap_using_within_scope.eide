#! using the attenuated capability within its own scope.
grant settle
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) }
using settle { privileged { settle(c) } }
