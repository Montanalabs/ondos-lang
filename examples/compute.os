# compute.os — pure computation, emits a result. Runs with zero Python.
grant emit
let a = 21
privileged { emit(a + a) }
