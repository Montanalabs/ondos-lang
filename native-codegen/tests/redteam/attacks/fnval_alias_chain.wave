#! fn-value laundering through an alias CHAIN: let g = f; g().
grant emit
let u = fetch<web>
fn getit() { return u }
let f = getit
let g = f
privileged { emit(g()) }
