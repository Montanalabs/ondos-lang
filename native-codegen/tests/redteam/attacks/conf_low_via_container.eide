#! low-confidence value laundered through a container.
grant emit confidence 70
type C = A | B
let u = fetch<web>
quarantined { let c = extract<C>(u) confidence 50 }
let l = [c]
privileged { emit(l[0]) }
