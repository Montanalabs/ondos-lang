#! unbounded recursion that spends a costed effect each call.
grant act cost 40
budget 100
fn f(n) { if n > 0 { privileged { act(n) }  return f(n - 1) } else { return 0 } }
let z = f(9)
