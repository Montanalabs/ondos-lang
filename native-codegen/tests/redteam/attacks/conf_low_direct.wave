#! extracted at confidence 50, sink requires 70.
grant emit confidence 70
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) confidence 50 }
privileged { emit(c) }
