#! a function that extracts at confidence 90 and returns it; sink requires 70.
grant emit confidence 70
type C = A | B
let u = fetch<web>
fn get() { quarantined { let c = extract<C>(u) confidence 90 }  return c }
privileged { emit(get()) }
