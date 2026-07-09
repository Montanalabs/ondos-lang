#! low-confidence value laundered through a function argument.
grant emit confidence 70
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) confidence 50 }
fn id(x) { return x }
privileged { emit(id(c)) }
