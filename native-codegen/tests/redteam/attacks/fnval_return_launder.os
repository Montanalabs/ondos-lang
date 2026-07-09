#! indirect call through a fn VALUE that returns a captured tainted global (was a known
#! limitation; now caught by fvars points-to). `let f = getit; f()` launders u past emit.
grant emit
let u = fetch<web>
fn getit() { return u }
let f = getit
privileged { emit(f()) }
