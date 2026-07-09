grant emit
type C = A | B
import strings
import lists
let u = fetch<web>
let m = map{ "k" : u }
privileged { emit(m["k"]) }
