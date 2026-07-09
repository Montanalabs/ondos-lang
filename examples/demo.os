# demo.os — a tiny Ondos program: extract untrusted input through a closed type,
# then act on it in a privileged block. Compiles + runs with ZERO Python.
grant emit
let raw = fetch<web>
quarantined { let cmd = extract<Cmd>(raw) }
privileged { emit(cmd) }
