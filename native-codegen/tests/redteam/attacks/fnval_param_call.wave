#! higher-order laundering: a fn value passed to a parameter and called inside it.
grant emit
let u = fetch<web>
fn getit() { return u }
fn apply2(h) { return h() }
privileged { emit(apply2(getit)) }
