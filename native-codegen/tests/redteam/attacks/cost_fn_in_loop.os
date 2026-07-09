#! a costed function called inside a loop (unbounded spend).
grant act cost 30
budget 100
fn spend() { let t = 1
  privileged { act(t) } }
let i = 5
while i > 0 { let z = spend()
  i = i - 1 }
