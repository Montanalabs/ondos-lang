grant emit
type C = A | B
import strings
import lists
let u = fetch<web>
let l = [u]
privileged { emit(first(l)) }
