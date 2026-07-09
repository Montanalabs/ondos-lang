grant emit
type C = A | B
import strings
import lists
let u = fetch<web>
fn src() { let x = fetch<web>
  return x }
let w = src()
fn leak() { privileged { emit(w) } }
let z = leak()
