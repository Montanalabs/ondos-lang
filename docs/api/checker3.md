# examples/checker3

The injection-safety checker. Enforces trust (taint), cost, reversibility,
confidence, the effect-kind `allow` policy, and capability attenuation, then
emits SAFE or UNSAFE. This is the authoritative gate `native-codegen/check` runs.
- **@requires** loadSource — reads the program under check
- **@effect** io — emits the verdict

### `fn taint_of(e, tnt, ft, rt, smap)`

Whether an expression is tainted, with per-field record precision and
interprocedural call flow. `fetch`, `input`-capability reads, and functions that
return taint unconditionally are sources; a function that drops its tainted
argument yields a trusted result.
- **@param** e — the expression `Node`
- **@param** tnt — the tainted variable names in scope
- **@param** ft — tainted `var#field` composite keys (per-field record taint)
- **@param** rt — record-typed variable names
- **@param** smap — the flow summary (names/flowset/leakset/aleak/inputs/aret)
- **@returns** — true if `e` evaluates to tainted data
- **@pure**

### `fn build_smap(ss)`

Build the interprocedural flow summary used throughout the taint analysis:
user-fn names, the per-position flowset (which params reach the return), the
leakset (params that reach a sink), the always-leak and always-tainted-return
sets, and the input-capability names. Iterated to a fixpoint.
- **@param** ss — the program's top-level statements
- **@returns** — the flow-summary record
- **@pure**

### `fn check_program(tree)`

The TRUST pass: verify no tainted data reaches a sink, a control-flow decision,
or a trusted position without crossing `extract` — through functions, blocks, and
match arms. Returns a violation count (0 = safe on the trust axis).
- **@param** tree — the program `Prog` node
- **@returns** — the number of trust violations
- **@pure**

### `fn cost_check(tree)`

The COST pass: if the program declares a `budget`, verify the static worst-case
cost (sequences sum, branches take the max, recursion is bounded) stays within it.
- **@param** tree — the program `Prog` node
- **@returns** — 1 if the budget is exceeded, else 0
- **@pure**

### `fn conf_check(tree)`

The CONFIDENCE pass: every value carries a certainty floor (0–100) that flows by
MIN; verify each sink argument meets the sink's required floor, propagating the
floor across function returns (`cret`).
- **@param** tree — the program `Prog` node
- **@returns** — 1 if any sink receives an under-confident argument, else 0
- **@pure**
