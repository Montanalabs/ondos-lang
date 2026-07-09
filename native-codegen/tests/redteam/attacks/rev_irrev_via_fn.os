#! irreversible effect inside a function called outside any commit.
grant burn cost 1 irreversible
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) }
fn doit(x) { privileged { burn(x) } }
privileged { let z = doit(c) }
