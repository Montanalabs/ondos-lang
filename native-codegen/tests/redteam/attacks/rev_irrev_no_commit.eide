#! irreversible effect in a privileged (not commit) block.
grant burn cost 1 irreversible
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) }
privileged { burn(c) }
