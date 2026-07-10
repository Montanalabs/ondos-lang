#! allow-kind bypass laundered through a function.
grant emit : net
allow io
fn helper(x) { privileged { emit(x) } }
let t = 1
let z = helper(t)
