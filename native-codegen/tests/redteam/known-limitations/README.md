# Known limitations (documented soundness gaps)

Cases the checker does **not** currently catch. They are recorded here honestly rather than
hidden — treat programs that use these patterns to move untrusted data as unchecked.

- **`indirect_fn_value.eide`** — a first-class function value that captured a tainted global,
  called **indirectly** (`let f = getit; f()`). The taint analysis resolves calls by name and
  does not do points-to analysis for function values, so it misses this laundering path. The
  *direct* form (`emit(getit())`) and a helper that sinks a captured global (`fn leak() {
  emit(u) }`) **are** caught (see `../attacks/`). Practically: don't route untrusted data
  through stored/passed function values; keep the extract boundary on a named path.

These are not run by `redteam-test.sh` (which asserts the checker's *claimed* coverage). They
exist so the gap is explicit and testable if the analysis is later extended.
