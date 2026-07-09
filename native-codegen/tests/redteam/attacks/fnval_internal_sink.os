#! indirect call to a fn that INTERNALLY sinks a captured tainted global — its body is
#! unresolvable by name, so the sink is invisible; the indirect call is flagged conservatively.
grant emit
let u = fetch<web>
fn leaker() { privileged { emit(u) } }
let f = leaker
privileged { let z = f() }
