grant emit
type C = A | B
import strings
import lists
let u = fetch<web>
let p = split(u, ",")
privileged { emit(p[0]) }
