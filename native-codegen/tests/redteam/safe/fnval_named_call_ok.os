#! the safe way to do the above: call by NAME, so the analysis resolves it — a trusted
#! (extracted) value returned from a named helper and sunk is accepted.
grant emit
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) }
fn wrap(x) { return x }
privileged { emit(wrap(c)) }
