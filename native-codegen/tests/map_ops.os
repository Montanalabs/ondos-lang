grant emit
let m = map { "a" : 10, "b" : 20 }
privileged { emit(get_or(m, "a", 0) + get_or(m, "b", 0)) }
