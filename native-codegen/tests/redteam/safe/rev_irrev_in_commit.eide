#! irreversible effect inside a function, called from a commit block.
grant burn cost 1 irreversible
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) }
fn doit(x) { commit { burn(x) } }
commit { let z = doit(c) }
