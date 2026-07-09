#! The injection-safety checker. Enforces trust (taint), cost, reversibility,
#! confidence, the effect-kind `allow` policy, and capability attenuation, then
#! emits SAFE or UNSAFE. This is the authoritative gate `native-codegen/check` runs.
#! @requires loadSource — reads the program under check
#! @effect io — emits the verdict

# checker3.os — a CONTEXT-AWARE TRUST CHECKER for Ondos, written in Ondos.
# The faithful successor to checker2.os: it tracks which variables are tainted
# (aliasing + flow), threads a CONTEXT through the walk ("top"/"quar"/"priv"),
# and enforces the full trust discipline the Python reference checker enforces
# on the trust axis:
#
#   * a sink (effect) may ONLY be called inside a privileged block;
#   * a sink's arguments must be TRUSTED (tainted arg = injection = violation);
#   * `fetch<T>` (a taint source) may NOT appear in a privileged block;
#   * `extract<T>` (the trust bridge) is ONLY allowed in a quarantined block;
#   * a privileged block may NOT be opened inside a quarantined block;
#   * you may NOT branch / loop / match on tainted data (implicit-flow safety);
#   * a privileged context may NOT reference a tainted SCALAR (defense in depth),
#     while a tainted CONTAINER is DEFERRED to its per-field/element access;
#   * RECORDS carry PER-FIELD taint: a record with a tainted field is tainted as
#     a whole (can't reach a sink whole), but accessing a TRUSTED field of it
#     yields a trusted value — matching the Python checker's per-field precision.
#
# State threaded through the walk (St):
#   tnt  = tainted variable names (scalars + whole containers)
#   tntc = the subset of tnt that are CONTAINERS (list/record/map)
#   ft   = tainted "var#field" composite keys (per-field record taint)
#   rt   = record variable names whose fields are individually tracked
#   bad  = violation count
#
# Verdict: SAFE (0 violations) / UNSAFE. Differential-tested to agree with the
# Python checker's ACCEPT/REJECT on a trust corpus (scratchpad/diff_checker.py).
import ondos_ast

grant loadSource trusted
grant emit

type St = St(tnt, tntc, ft, rt, bad, bl)
# Confidence-pass state: parallel var-name / floor lists + violation count.
type Cst = Cst(cn, cv, bad)

# A capability is a SINK (effect) iff its grant modifiers do NOT mark it as a
# `trusted` read or an `input` capability (those are data SOURCES, not sinks).
fn is_effect_mods(mods) { return includes(mods, "trusted") == false and includes(mods, "input") == false }

fn add_sinks(names, mods, j, acc) {
  if j >= len(names) {
    return acc
  } else {
    if is_effect_mods(mods[j]) { return add_sinks(names, mods, j + 1, append(acc, names[j])) } else { return add_sinks(names, mods, j + 1, acc) }
  }
}

# Collect the program's granted sink names from its top-level `grant`s — the
# real sink set (replaces the old hard-coded is_sink name heuristic).
fn collect_sinks(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Grant(names, mods) => { return collect_sinks(ss, i + 1, add_sinks(names, mods, 0, acc)) }
      _ => { return collect_sinks(ss, i + 1, acc) }
    }
  }
}

# An `input`-modified capability is an UNTRUSTED data source: calling it yields
# tainted data (e.g. `grant readFile input` -> `readFile("x")` is tainted), exactly
# like `fetch<T>`. (A `trusted` read is a source too, but a TRUSTED one, so it does
# not taint.) These names drive taint_of's Call rule.
fn add_inputs(names, mods, j, acc) {
  if j >= len(names) {
    return acc
  } else {
    if includes(mods[j], "input") { return add_inputs(names, mods, j + 1, append(acc, names[j])) } else { return add_inputs(names, mods, j + 1, acc) }
  }
}

fn collect_inputs(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Grant(names, mods) => { return collect_inputs(ss, i + 1, add_inputs(names, mods, 0, acc)) }
      _ => { return collect_inputs(ss, i + 1, acc) }
    }
  }
}

# A privileged-class context (holds capabilities): plain `privileged` OR `commit`
# (commit additionally permits irreversible effects).
fn is_priv_class(ctx) { return ctx == "priv" or ctx == "commit" }

# The program-level capability environment threaded through the walk (bundled so
# future axes just add fields): granted sink names + the irreversible subset.
fn is_sink(name, env) { return includes(env.sinks, name) }

fn is_irrev(name, env) { return includes(env.irrev, name) }

fn add_irrev(names, mods, j, acc) {
  if j >= len(names) {
    return acc
  } else {
    if includes(mods[j], "irreversible") { return add_irrev(names, mods, j + 1, append(acc, names[j])) } else { return add_irrev(names, mods, j + 1, acc) }
  }
}

fn collect_irrev(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Grant(names, mods) => { return collect_irrev(ss, i + 1, add_irrev(names, mods, 0, acc)) }
      _ => { return collect_irrev(ss, i + 1, acc) }
    }
  }
}

# --- effect KINDS + allow policy ----------------------------------------
# The kind of an effect from its `:kind` modifier (default "effect").
fn mods_kind(mods, i) {
  if i >= len(mods) {
    return "effect"
  } else {
    if mods[i] == ":kind" { return mods[i + 1] } else { return mods_kind(mods, i + 1) }
  }
}

fn add_kinds(names, mods, j, acc) {
  if j >= len(names) {
    return acc
  } else {
    if is_effect_mods(mods[j]) { return add_kinds(names, mods, j + 1, append(acc, mods_kind(mods[j], 0))) } else { return add_kinds(names, mods, j + 1, acc) }
  }
}

# Effect kinds, parallel to collect_sinks' names (same effect-filtering order).
fn collect_kinds(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Grant(names, mods) => { return collect_kinds(ss, i + 1, add_kinds(names, mods, 0, acc)) }
      _ => { return collect_kinds(ss, i + 1, acc) }
    }
  }
}

fn find_allow(ss, i) {
  if i >= len(ss) {
    return []
  } else {
    match ss[i] {
      Allow(kinds) => { return kinds }
      _ => { return find_allow(ss, i + 1) }
    }
  }
}

fn has_allow(ss, i) {
  if i >= len(ss) {
    return false
  } else {
    match ss[i] {
      Allow(kinds) => { return true }
      _ => { return has_allow(ss, i + 1) }
    }
  }
}

# Under the allow policy (if any), an effect's kind must be permitted.
fn kind_bad(nm, env) {
  if env.haspolicy {
    let ki = find_index(env.sinks, nm)
    if ki >= 0 {
      if includes(env.allowed, env.kinds[ki]) { return 0 } else { return 1 }
    } else {
      return 0
    }
  } else {
    return 0
  }
}

# --- capability attenuation (using) -------------------------------------
# Intersection: the elements of `a` also present in `b` (authority narrows).
fn intersect(a, b, i, acc) {
  if i >= len(a) {
    return acc
  } else {
    if includes(b, a[i]) { return intersect(a, b, i + 1, append(acc, a[i])) } else { return intersect(a, b, i + 1, acc) }
  }
}

# A `using` may only name GRANTED capabilities (else it's a violation).
fn caps_bad(caps, i, env) {
  if i >= len(caps) { return 0 } else { return b2i(includes(env.sinks, caps[i]) == false) + caps_bad(caps, i + 1, env) }
}

fn b2i(x) {
  if x { return 1 } else { return 0 }
}

# Drop every occurrence of `nm` from `xs`.
fn without(xs, nm, i, acc) {
  if i >= len(xs) {
    return acc
  } else {
    if xs[i] == nm { return without(xs, nm, i + 1, acc) } else { return without(xs, nm, i + 1, append(acc, xs[i])) }
  }
}

# Drop every entry of `xs` that starts with `prefix` (clears a record's old
# "var#field" keys when the variable is re-bound).
fn without_prefix(xs, prefix, i, acc) {
  if i >= len(xs) {
    return acc
  } else {
    if starts_with(xs[i], prefix) { return without_prefix(xs, prefix, i + 1, acc) } else { return without_prefix(xs, prefix, i + 1, append(acc, xs[i])) }
  }
}

# --- taint of an expression (data flow), with per-field record precision +
# INTERPROCEDURAL calls. `smap` = the per-fn flow summary {names, params, flows}
# (flows[i] = the params of fn i whose taint reaches its return). A call is
# tainted iff an arg at a FLOWING param position is tainted — so a fn that drops
# its tainted arg yields a trusted result. When `smap` has no entry for a name
# (an effect, builtin, unknown, or during summary PRE-computation with an empty
# smap) it falls back to taint_any = every arg flows (sound over-approximation).
## Whether an expression is tainted, with per-field record precision and
## interprocedural call flow. `fetch`, `input`-capability reads, and functions that
## return taint unconditionally are sources; a function that drops its tainted
## argument yields a trusted result.
## @param e — the expression `Node`
## @param tnt — the tainted variable names in scope
## @param ft — tainted `var#field` composite keys (per-field record taint)
## @param rt — record-typed variable names
## @param smap — the flow summary (names/flowset/leakset/aleak/inputs/aret)
## @returns — true if `e` evaluates to tainted data
## @pure
fn taint_of(e, tnt, ft, rt, smap) {
  match e {
    Fetch(src) => { return true }
    Extract(ty, inner, conf) => {
      return false  # extract is the trust bridge
    }
    VarRef(nm) => { return includes(tnt, nm) }
    IntLit(v) => { return false }
    DecLit(v) => { return false }
    Call(nm, ar) => {
      # An INDIRECT call — through a variable/param holding a function value — cannot
      # be resolved by name, so its result is conservatively tainted (closes the
      # first-class-fn laundering hole: `let f = getit; f()`, `apply(getit)`).
      # An input-capability call is itself a taint source; a fn that ALWAYS returns
      # tainted data (internal source reaches a return, no tainted param needed) is
      # tainted regardless of args; otherwise fall to interprocedural param-flow.
      if includes(smap.fvars, nm) {
        return true
      } else {
      if includes(smap.inputs, nm) {
        return true
      } else {
        if includes(smap.aret, nm) {
          return true
        } else {
          if includes(smap.names, nm) { return call_flows_tainted(ar, nm, 0, tnt, ft, rt, smap) } else { return taint_any(ar, tnt, ft, rt, smap, 0) }
        }
      }
      }
    }
    Bin(op, l, r) => { return taint_of(l, tnt, ft, rt, smap) or taint_of(r, tnt, ft, rt, smap) }
    Prog(ss) => { return false }
    Let(nm, x) => { return false }
    Quar(bd) => { return false }
    Priv(bd) => { return false }
    Commit(bd) => { return false }
    Using(caps, bd) => { return false }
    FnDef(fname, ps, body) => { return false }
    Ret(e2) => { return false }
    If(c, tb, eb) => { return false }
    While(c, wb) => { return false }
    Asgn(nm, x) => { return false }
    RecLit(fnames, fvals) => { return taint_any(fvals, tnt, ft, rt, smap, 0) }
    FieldAcc(rec, fname) => {
      # per-field precision: for `r.f` where r is a tracked record, consult that
      # field's own taint; otherwise fall back to the whole-container taint.
      let rn = var_name(rec)
      if rn != "" and includes(rt, rn) { return includes(ft, rn + "#" + fname) } else { return taint_of(rec, tnt, ft, rt, smap) }
    }
    ListLit(elems) => { return taint_any(elems, tnt, ft, rt, smap, 0) }
    MapLit(kexprs, vexprs) => { return taint_any(kexprs, tnt, ft, rt, smap, 0) or taint_any(vexprs, tnt, ft, rt, smap, 0) }
    IndexAcc(cont, idx) => { return taint_of(cont, tnt, ft, rt, smap) or taint_of(idx, tnt, ft, rt, smap) }
    TypeDecl(tname, vnames, ptypes) => { return false }
    Match(scrut, arms) => { return false }
    Import(mname) => { return false }
    Grant(names, mods) => { return false }
    StrLit(sv) => { return false }
    BoolLit(bv) => { return false }
    Budget(n) => { return false }
    Allow(kinds) => { return false }
  }
}

fn taint_any(ar, tnt, ft, rt, smap, i) {
  if i >= len(ar) {
    return false
  } else {
    if taint_of(ar[i], tnt, ft, rt, smap) { return true } else { return taint_any(ar, tnt, ft, rt, smap, i + 1) }
  }
}

# A call is tainted iff some arg at a FLOWING param position is tainted. Flowing
# positions are looked up in the FLAT `smap.flowset` ("fnname#position" keys) —
# a flat list<str> membership, avoiding nested lists (the depth-3 shape clamp).
fn call_flows_tainted(ar, nm, i, tnt, ft, rt, smap) {
  if i >= len(ar) {
    return false
  } else {
    if includes(smap.flowset, nm + "#" + i) and taint_of(ar[i], tnt, ft, rt, smap) { return true } else { return call_flows_tainted(ar, nm, i + 1, tnt, ft, rt, smap) }
  }
}

# --- interprocedural flow summaries -------------------------------------
# A fn body is "straight-line" (only let/asgn/return) iff we compute EXACT
# per-param flow; a body with control flow / blocks stays CONSERVATIVE (all
# params flow) — sound (never under-taints), preserving every real taint path.
fn is_straight(body, i) {
  if i >= len(body) {
    return true
  } else {
    match body[i] {
      Let(nm, e) => { return is_straight(body, i + 1) }
      Asgn(nm, e) => { return is_straight(body, i + 1) }
      Ret(e) => { return is_straight(body, i + 1) }
      _ => { return false }
    }
  }
}

# Does the taint in `tnt` reach a `return` of this straight-line body? (taint_of
# with the EMPTY smap `es` -> nested calls stay conservative, no summary cycle.)
fn straight_ret(body, i, tnt, es) {
  if i >= len(body) {
    return false
  } else {
    match body[i] {
      Ret(e) => { return taint_of(e, tnt, [], [], es) or straight_ret(body, i + 1, tnt, es) }
      Let(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return straight_ret(body, i + 1, append(cl, nm), es) } else { return straight_ret(body, i + 1, cl, es) }
      }
      Asgn(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return straight_ret(body, i + 1, append(cl, nm), es) } else { return straight_ret(body, i + 1, cl, es) }
      }
      _ => { return straight_ret(body, i + 1, tnt, es) }
    }
  }
}

# The params whose taint flows to the return (probe each param alone).
fn flow_params(params, body, j, acc, es) {
  if j >= len(params) {
    return acc
  } else {
    if straight_ret(body, 0, [params[j]], es) { return flow_params(params, body, j + 1, append(acc, params[j]), es) } else { return flow_params(params, body, j + 1, acc, es) }
  }
}

# Add "fn#position" keys for the flowing param positions of one function.
fn add_flowset(fn2, params, flows, p, acc) {
  if p >= len(params) {
    return acc
  } else {
    if includes(flows, params[p]) { return add_flowset(fn2, params, flows, p + 1, append(acc, fn2 + "#" + p)) } else { return add_flowset(fn2, params, flows, p + 1, acc) }
  }
}

# Build the flat flowset by walking the top-level statements: for each FnDef,
# use the `body`/`ps` bound by the match (their ADT field types are preserved —
# collecting bodies into a list-of-lists and indexing it hits the depth-3 shape
# clamp). Straight-line bodies -> exact flowing positions; control-flow -> all.
fn build_flowset(ss, i, acc, es) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if is_straight(body, 0) { return build_flowset(ss, i + 1, add_flowset(fname, ps, flow_params(ps, body, 0, [], es), 0, acc), es) } else { return build_flowset(ss, i + 1, add_flowset(fname, ps, ps, 0, acc), es) }
      }
      _ => { return build_flowset(ss, i + 1, acc, es) }
    }
  }
}

# --- fn-body LEAK detection: which params reach a SINK inside a body ---------
# Transitive: a param passed at a known-leaking position of a nested user-fn call
# also leaks. `pl` = leakset-so-far ("fn#pos"), `sinks` = granted sink names,
# `es` = empty flow-summary (taint_of stays intra-procedural while probing).
fn pos_leaks(nm, ar, p, tnt, pl, es) {
  if p >= len(ar) {
    return false
  } else {
    if includes(pl, nm + "#" + p) and taint_of(ar[p], tnt, [], [], es) { return true } else { return pos_leaks(nm, ar, p + 1, tnt, pl, es) }
  }
}

fn call_leaks(nm, ar, tnt, sinks, pl, es) {
  if includes(sinks, nm) {
    if taint_any(ar, tnt, [], [], es, 0) { return true } else { return args_leak(ar, 0, tnt, sinks, pl, es) }
  } else {
    if pos_leaks(nm, ar, 0, tnt, pl, es) { return true } else { return args_leak(ar, 0, tnt, sinks, pl, es) }
  }
}

fn args_leak(ar, p, tnt, sinks, pl, es) {
  if p >= len(ar) { return false } else { return expr_leaks(ar[p], tnt, sinks, pl, es) or args_leak(ar, p + 1, tnt, sinks, pl, es) }
}

fn expr_leaks(e, tnt, sinks, pl, es) {
  match e {
    Call(nm, ar) => { return call_leaks(nm, ar, tnt, sinks, pl, es) }
    Bin(op, l, r) => { return expr_leaks(l, tnt, sinks, pl, es) or expr_leaks(r, tnt, sinks, pl, es) }
    Extract(ty, inner, conf) => { return expr_leaks(inner, tnt, sinks, pl, es) }
    RecLit(fnames, fvals) => { return args_leak(fvals, 0, tnt, sinks, pl, es) }
    ListLit(elems) => { return args_leak(elems, 0, tnt, sinks, pl, es) }
    MapLit(kexprs, vexprs) => { return args_leak(kexprs, 0, tnt, sinks, pl, es) or args_leak(vexprs, 0, tnt, sinks, pl, es) }
    IndexAcc(cont, idx) => { return expr_leaks(cont, tnt, sinks, pl, es) or expr_leaks(idx, tnt, sinks, pl, es) }
    FieldAcc(rec, fname) => { return expr_leaks(rec, tnt, sinks, pl, es) }
    _ => { return false }
  }
}

fn leak_bind(nm, e, tnt, es) {
  if taint_of(e, tnt, [], [], es) { return append(without(tnt, nm, 0, []), nm) } else { return without(tnt, nm, 0, []) }
}

fn arms_leak(arms, i, tnt, sinks, pl, es) {
  if i >= len(arms) { return false } else { return leak_body(arms[i].body, 0, tnt, sinks, pl, es) or arms_leak(arms, i + 1, tnt, sinks, pl, es) }
}

fn leak_body(body, i, tnt, sinks, pl, es) {
  if i >= len(body) {
    return false
  } else {
    match body[i] {
      Let(nm, e) => {
        if expr_leaks(e, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, leak_bind(nm, e, tnt, es), sinks, pl, es) }
      }
      Asgn(nm, e) => {
        if expr_leaks(e, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, leak_bind(nm, e, tnt, es), sinks, pl, es) }
      }
      Call(nm, ar) => {
        if call_leaks(nm, ar, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      Ret(e) => {
        if expr_leaks(e, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      If(c, tb, eb) => {
        if leak_body(tb, 0, tnt, sinks, pl, es) or leak_body(eb, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      While(c, wb) => {
        if leak_body(wb, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      Quar(bd) => {
        if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      Priv(bd) => {
        if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      Commit(bd) => {
        if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      Using(caps, bd) => {
        if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      Match(scrut, arms) => {
        if arms_leak(arms, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) }
      }
      _ => { return leak_body(body, i + 1, tnt, sinks, pl, es) }
    }
  }
}

fn leak_params(fname, ps, body, j, acc, sinks, pl, es) {
  if j >= len(ps) {
    return acc
  } else {
    if leak_body(body, 0, [ps[j]], sinks, pl, es) { return leak_params(fname, ps, body, j + 1, append(acc, fname + "#" + j), sinks, pl, es) } else { return leak_params(fname, ps, body, j + 1, acc, sinks, pl, es) }
  }
}

fn build_leakset(ss, i, acc, sinks, pl, es) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => { return build_leakset(ss, i + 1, leak_params(fname, ps, body, 0, acc, sinks, pl, es), sinks, pl, es) }
      _ => { return build_leakset(ss, i + 1, acc, sinks, pl, es) }
    }
  }
}

# Iterate the leakset to a fixpoint (monotone growth -> converges at stable size).
fn build_leakset_fix(ss, prev, sinks, es) {
  let next = build_leakset(ss, 0, [], sinks, prev, es)
  if len(next) == len(prev) { return next } else { return build_leakset_fix(ss, next, sinks, es) }
}

# Functions that ALWAYS leak — sink tainted data with NO tainted param (i.e. a
# fetch inside the body reaches a sink). Calling such a fn is always a violation.
fn build_aleak(ss, i, acc, sinks, pl, es) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if leak_body(body, 0, [], sinks, pl, es) { return build_aleak(ss, i + 1, append(acc, fname), sinks, pl, es) } else { return build_aleak(ss, i + 1, acc, sinks, pl, es) }
      }
      _ => { return build_aleak(ss, i + 1, acc, sinks, pl, es) }
    }
  }
}

# The check at a call site: a tainted arg passed at a LEAKING position of a
# called fn means that tainted data reaches a sink inside the body -> violation.
fn leak_pos_bad(nm, ar, p, tnt, ft, rt, smap) {
  if p >= len(ar) {
    return 0
  } else {
    if includes(smap.leakset, nm + "#" + p) and taint_of(ar[p], tnt, ft, rt, smap) { return 1 + leak_pos_bad(nm, ar, p + 1, tnt, ft, rt, smap) } else { return leak_pos_bad(nm, ar, p + 1, tnt, ft, rt, smap) }
  }
}

# Checks calls WITHIN an expression: the cheap precomputed leak-set (a tainted
# arg reaching a sink inside the body) PLUS a full context-sensitive body check
# (`fnbody_bad`) for every user-fn call — so a discipline / implicit-flow
# violation inside a fn called in ANY position (let-RHS, sink arg, condition, ...)
# is caught, not just statement-position calls.
fn leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen) {
  match e {
    Call(nm, ar) => {
      # An INDIRECT call (through a fn-value var/param) cannot be verified in this
      # context — the callee body is not resolvable by name, so its internal effects
      # (a captured-global sink, an irreversible effect, an attenuation escape) are
      # invisible. Conservatively count it a violation.
      let base = leak_pos_bad(nm, ar, 0, tnt, ft, rt, env.smap) + b2i(includes(env.smap.aleak, nm)) + b2i(includes(env.smap.fvars, nm)) + leak_bad_list(ar, 0, tnt, ft, rt, ctx, env, att, avail, seen)
      if includes(env.smap.names, nm) { return base + fnbody_bad(nm, ar, tnt, ft, rt, ctx, env, att, avail, seen) } else { return base }
    }
    Bin(op, l, r) => { return leak_bad(l, tnt, ft, rt, ctx, env, att, avail, seen) + leak_bad(r, tnt, ft, rt, ctx, env, att, avail, seen) }
    Extract(ty, inner, conf) => { return leak_bad(inner, tnt, ft, rt, ctx, env, att, avail, seen) }
    RecLit(fnames, fvals) => { return leak_bad_list(fvals, 0, tnt, ft, rt, ctx, env, att, avail, seen) }
    ListLit(elems) => { return leak_bad_list(elems, 0, tnt, ft, rt, ctx, env, att, avail, seen) }
    MapLit(kexprs, vexprs) => { return leak_bad_list(kexprs, 0, tnt, ft, rt, ctx, env, att, avail, seen) + leak_bad_list(vexprs, 0, tnt, ft, rt, ctx, env, att, avail, seen) }
    IndexAcc(cont, idx) => { return leak_bad(cont, tnt, ft, rt, ctx, env, att, avail, seen) + leak_bad(idx, tnt, ft, rt, ctx, env, att, avail, seen) }
    FieldAcc(rec, fname) => { return leak_bad(rec, tnt, ft, rt, ctx, env, att, avail, seen) }
    _ => { return 0 }
  }
}

fn leak_bad_list(xs, i, tnt, ft, rt, ctx, env, att, avail, seen) {
  if i >= len(xs) { return 0 } else { return leak_bad(xs[i], tnt, ft, rt, ctx, env, att, avail, seen) + leak_bad_list(xs, i + 1, tnt, ft, rt, ctx, env, att, avail, seen) }
}

# --- ALWAYS-RETURNS-TAINTED (aret) ------------------------------------------
# A fn is in `aret` when its return can carry taint that arises INSIDE the body
# (a `fetch` or input-capability read) with NO tainted parameter — so calling it
# yields tainted data unconditionally (e.g. `fn f() { return fetch<web> }`). This
# is the return-side dual of `aleak` (which is about internal taint reaching a
# SINK). Without it, `let r = f()` would leave `r` untrusted -> a laundering hole.
fn arms_ret_tainted(arms, i, tnt, es) {
  if i >= len(arms) { return false } else { return body_ret_tainted(arms[i].body, 0, tnt, es) or arms_ret_tainted(arms, i + 1, tnt, es) }
}

fn body_ret_tainted(body, i, tnt, es) {
  if i >= len(body) {
    return false
  } else {
    match body[i] {
      Ret(e) => {
        if taint_of(e, tnt, [], [], es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      Let(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return body_ret_tainted(body, i + 1, append(cl, nm), es) } else { return body_ret_tainted(body, i + 1, cl, es) }
      }
      Asgn(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return body_ret_tainted(body, i + 1, append(cl, nm), es) } else { return body_ret_tainted(body, i + 1, cl, es) }
      }
      If(c, tb, eb) => {
        if body_ret_tainted(tb, 0, tnt, es) or body_ret_tainted(eb, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      While(c, wb) => {
        if body_ret_tainted(wb, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      Match(scrut, arms) => {
        if arms_ret_tainted(arms, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      Quar(bd) => {
        if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      Priv(bd) => {
        if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      Commit(bd) => {
        if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      Using(caps, bd) => {
        if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) }
      }
      _ => { return body_ret_tainted(body, i + 1, tnt, es) }
    }
  }
}

fn build_aret(ss, i, acc, es) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if body_ret_tainted(body, 0, [], es) { return build_aret(ss, i + 1, append(acc, fname), es) } else { return build_aret(ss, i + 1, acc, es) }
      }
      _ => { return build_aret(ss, i + 1, acc, es) }
    }
  }
}

# Fixpoint: a fn returning the result of ANOTHER aret fn (`fn f(){return g()}`)
# only becomes visible once g is known, so iterate until the set stops growing.
fn build_aret_fix(ss, prev, inputs, fvars) {
  let es = { names : [], flowset : [], inputs : inputs, aret : prev, fvars : fvars }
  let next = build_aret(ss, 0, [], es)
  if len(next) == len(prev) { return next } else { return build_aret_fix(ss, next, inputs, fvars) }
}

# --- first-class function VALUES (points-to over-approximation) --------------
# The by-name call analysis resolves `f(x)` by looking `f` up in `smap.names`.
# A function VALUE stored in a variable (`let f = getit`, `let g = f`) or passed
# to a parameter (`apply(getit)`) is invoked INDIRECTLY (`f()`, the param `h()`)
# and escapes that resolution — so a fn that captured/returns tainted data could
# launder it. `fvars` is the set of variable/param NAMES that may hold a function
# value; a call through any of them is treated as tainted (sound: never
# under-taints). Builtins, sinks, and variant constructors are never in `fvars`,
# so legitimate calls are unaffected. Computed to a fixpoint over the program.
fn is_fnval(v, names, cur) { return includes(names, v) or includes(cur, v) }

fn add_uniq(set, x) { if includes(set, x) { return set } else { return append(set, x) } }

# An expression is a bare function reference iff it is a variable holding a fn value.
fn arg_fnval(e, names, cur) {
  let v = var_name(e)
  if v == "" { return false } else { return is_fnval(v, names, cur) }
}

# A fn-value passed at arg position i makes callee param i function-valued.
fn prop_params(ps, args, i, cur, names) {
  if i >= len(args) or i >= len(ps) {
    return cur
  } else {
    if arg_fnval(args[i], names, cur) { return prop_params(ps, args, i + 1, add_uniq(cur, ps[i]), names) } else { return prop_params(ps, args, i + 1, cur, names) }
  }
}

# Scan an expression for calls that pass a fn-value to a known fn's parameter.
fn fvars_expr(e, names, cur, ss) {
  match e {
    Call(nm, ar) => {
      if includes(names, nm) { return fvars_exprs(ar, 0, names, prop_params(find_fn_params(ss, nm, 0), ar, 0, cur, names), ss) } else { return fvars_exprs(ar, 0, names, cur, ss) }
    }
    Bin(op, l, r) => { return fvars_expr(r, names, fvars_expr(l, names, cur, ss), ss) }
    Extract(ty, inner, conf) => { return fvars_expr(inner, names, cur, ss) }
    RecLit(fnames, fvals) => { return fvars_exprs(fvals, 0, names, cur, ss) }
    ListLit(elems) => { return fvars_exprs(elems, 0, names, cur, ss) }
    MapLit(kx, vx) => { return fvars_exprs(vx, 0, names, fvars_exprs(kx, 0, names, cur, ss), ss) }
    IndexAcc(cont, idx) => { return fvars_expr(idx, names, fvars_expr(cont, names, cur, ss), ss) }
    FieldAcc(rec, fname) => { return fvars_expr(rec, names, cur, ss) }
    _ => { return cur }
  }
}

fn fvars_exprs(ar, i, names, cur, ss) {
  if i >= len(ar) { return cur } else { return fvars_exprs(ar, i + 1, names, fvars_expr(ar[i], names, cur, ss), ss) }
}

fn fvars_arms(arms, i, names, cur, ss) {
  if i >= len(arms) { return cur } else { return fvars_arms(arms, i + 1, names, fvars_stmts(arms[i].body, 0, names, cur, ss), ss) }
}

# Walk a statement body: `let/asgn x = <fn value>` binds x as a fn-value; recurse
# into blocks, control flow, match arms, and nested fn bodies.
fn fvars_stmts(body, i, names, cur, ss) {
  if i >= len(body) {
    return cur
  } else {
    match body[i] {
      Let(nm, e) => {
        let c1 = fvars_expr(e, names, cur, ss)
        if arg_fnval(e, names, c1) { return fvars_stmts(body, i + 1, names, add_uniq(c1, nm), ss) } else { return fvars_stmts(body, i + 1, names, c1, ss) }
      }
      Asgn(nm, e) => {
        let c1 = fvars_expr(e, names, cur, ss)
        if arg_fnval(e, names, c1) { return fvars_stmts(body, i + 1, names, add_uniq(c1, nm), ss) } else { return fvars_stmts(body, i + 1, names, c1, ss) }
      }
      Call(nm, ar) => { return fvars_stmts(body, i + 1, names, fvars_expr(Call(nm, ar), names, cur, ss), ss) }
      Ret(e) => { return fvars_stmts(body, i + 1, names, fvars_expr(e, names, cur, ss), ss) }
      If(c, tb, eb) => { return fvars_stmts(body, i + 1, names, fvars_stmts(eb, 0, names, fvars_stmts(tb, 0, names, cur, ss), ss), ss) }
      While(c, wb) => { return fvars_stmts(body, i + 1, names, fvars_stmts(wb, 0, names, cur, ss), ss) }
      Quar(bd) => { return fvars_stmts(body, i + 1, names, fvars_stmts(bd, 0, names, cur, ss), ss) }
      Priv(bd) => { return fvars_stmts(body, i + 1, names, fvars_stmts(bd, 0, names, cur, ss), ss) }
      Commit(bd) => { return fvars_stmts(body, i + 1, names, fvars_stmts(bd, 0, names, cur, ss), ss) }
      Using(caps, bd) => { return fvars_stmts(body, i + 1, names, fvars_stmts(bd, 0, names, cur, ss), ss) }
      Match(scrut, arms) => { return fvars_stmts(body, i + 1, names, fvars_arms(arms, 0, names, cur, ss), ss) }
      FnDef(fname, ps, fbody) => { return fvars_stmts(body, i + 1, names, fvars_stmts(fbody, 0, names, cur, ss), ss) }
      _ => { return fvars_stmts(body, i + 1, names, cur, ss) }
    }
  }
}

# Fixpoint: `let g = f` only resolves after `f` is known; passing g onward can
# taint another param, so iterate until the fn-value set stops growing.
fn build_fvars_fix(ss, names, prev) {
  let next = fvars_stmts(ss, 0, names, prev, ss)
  if len(next) == len(prev) { return next } else { return build_fvars_fix(ss, names, next) }
}

# The flow summary: user-fn names, the flat flowset of "fn#position" keys, the
# leakset ("fn#position" keys of params that reach a sink inside the body), the
# input-capability names (taint sources), and the always-returns-tainted set.
## Build the interprocedural flow summary used throughout the taint analysis:
## user-fn names, the per-position flowset (which params reach the return), the
## leakset (params that reach a sink), the always-leak and always-tainted-return
## sets, and the input-capability names. Iterated to a fixpoint.
## @param ss — the program's top-level statements
## @returns — the flow-summary record
## @pure
fn build_smap(ss) {
  let names = collect_fnames(ss, 0, [])
  let inputs = collect_inputs(ss, 0, [])
  let fvars = build_fvars_fix(ss, names, [])
  let aret = build_aret_fix(ss, [], inputs, fvars)
  let es = { names : [], flowset : [], inputs : inputs, aret : aret, fvars : fvars }
  let sinks = collect_sinks(ss, 0, [])
  let pl = build_leakset_fix(ss, [], sinks, es)
  return { names : names, flowset : build_flowset(ss, 0, [], es), leakset : pl, aleak : build_aleak(ss, 0, [], sinks, pl, es), inputs : inputs, aret : aret, fvars : fvars }
}

# Is `e` a CONTAINER-typed value? (record/list/map literal, or an alias thereof)
fn is_container_expr(e, tntc) {
  match e {
    RecLit(fnames, fvals) => { return true }
    ListLit(elems) => { return true }
    MapLit(kexprs, vexprs) => { return true }
    VarRef(nm) => { return includes(tntc, nm) }
    Fetch(src) => { return false }
    Extract(ty, inner, conf) => { return false }
    IntLit(v) => { return false }
    DecLit(v) => { return false }
    Call(nm, ar) => { return false }
    Bin(op, l, r) => { return false }
    Prog(ss) => { return false }
    Let(nm, x) => { return false }
    Quar(bd) => { return false }
    Priv(bd) => { return false }
    Commit(bd) => { return false }
    Using(caps, bd) => { return false }
    FnDef(fname, ps, body) => { return false }
    Ret(e2) => { return false }
    If(c, tb, eb) => { return false }
    While(c, wb) => { return false }
    Asgn(nm, x) => { return false }
    FieldAcc(rec, fname) => { return false }
    IndexAcc(cont, idx) => { return false }
    TypeDecl(tname, vnames, ptypes) => { return false }
    Match(scrut, arms) => { return false }
    Import(mname) => { return false }
    Grant(names, mods) => { return false }
    StrLit(sv) => { return false }
    BoolLit(bv) => { return false }
    Budget(n) => { return false }
    Allow(kinds) => { return false }
  }
}

# For a record literal `{f1: v1, ...}` bound to `nm`, record each tainted field
# as a "nm#field" key so a later `nm.field` access sees that field's own taint.
fn add_fields(nm, fnames, fvals, i, acc, tnt, ft, rt, smap) {
  if i >= len(fnames) {
    return acc
  } else {
    if taint_of(fvals[i], tnt, ft, rt, smap) { return add_fields(nm, fnames, fvals, i + 1, append(acc, nm + "#" + fnames[i]), tnt, ft, rt, smap) } else { return add_fields(nm, fnames, fvals, i + 1, acc, tnt, ft, rt, smap) }
  }
}

# Copy field-taint entries from a source record's "oldp<field>" keys to "newp<field>"
# (so an aliased record keeps per-field precision).
fn copy_fields(ft, oldp, newp, i, acc) {
  if i >= len(ft) {
    return acc
  } else {
    if starts_with(ft[i], oldp) {
      let suffix = substring(ft[i], len(oldp), len(ft[i]))
      return copy_fields(ft, oldp, newp, i + 1, append(acc, newp + suffix))
    } else {
      return copy_fields(ft, oldp, newp, i + 1, acc)
    }
  }
}

# Bind `nm` to `e`, updating all taint sets. Records get per-field tracking.
fn bind(nm, e, tnt, tntc, ft, rt, smap) {
  let cleared = without(tnt, nm, 0, [])
  let clearedc = without(tntc, nm, 0, [])
  let ft1 = without_prefix(ft, nm + "#", 0, [])
  let rt1 = without(rt, nm, 0, [])
  match e {
    RecLit(fnames, fvals) => {
      let ft2 = add_fields(nm, fnames, fvals, 0, ft1, tnt, ft, rt, smap)
      if taint_any(fvals, tnt, ft, rt, smap, 0) { return St(append(cleared, nm), append(clearedc, nm), ft2, append(rt1, nm), 0) } else { return St(cleared, clearedc, ft2, append(rt1, nm), 0) }
    }
    VarRef(m) => {
      if includes(rt, m) {
        # alias of a tracked record: copy its per-field taint so nm.field stays precise
        let ft2 = copy_fields(ft, m + "#", nm + "#", 0, ft1)
        if includes(tnt, m) { return St(append(cleared, nm), append(clearedc, nm), ft2, append(rt1, nm), 0) } else { return St(cleared, clearedc, ft2, append(rt1, nm), 0) }
      } else {
        if includes(tnt, m) {
          if includes(tntc, m) { return St(append(cleared, nm), append(clearedc, nm), ft1, rt1, 0) } else { return St(append(cleared, nm), clearedc, ft1, rt1, 0) }
        } else {
          return St(cleared, clearedc, ft1, rt1, 0)
        }
      }
    }
    _ => {
      if taint_of(e, tnt, ft, rt, smap) {
        if is_container_expr(e, tntc) {
          return St(append(cleared, nm), append(clearedc, nm), ft1, rt1, 0)  # tainted container
        } else {
          return St(append(cleared, nm), clearedc, ft1, rt1, 0)  # tainted scalar
        }
      } else {
        return St(cleared, clearedc, ft1, rt1, 0)  # trusted
      }
    }
  }
}

# --- context violations WITHIN an expression ----------------------------
fn expr_bad(e, tnt, tntc, ctx) {
  match e {
    Fetch(src) => { return b2i(is_priv_class(ctx)) }
    Extract(ty, inner, conf) => { return b2i(ctx != "quar") + expr_bad(inner, tnt, tntc, ctx) }
    VarRef(nm) => {
      # tainted scalar (tainted AND not a container) referenced in privileged-class
      if is_priv_class(ctx) and includes(tnt, nm) and includes(tntc, nm) == false { return 1 } else { return 0 }
    }
    Bin(op, l, r) => { return expr_bad(l, tnt, tntc, ctx) + expr_bad(r, tnt, tntc, ctx) }
    Call(nm, ar) => { return expr_bad_list(ar, 0, tnt, tntc, ctx) }
    RecLit(fnames, fvals) => { return expr_bad_list(fvals, 0, tnt, tntc, ctx) }
    ListLit(elems) => { return expr_bad_list(elems, 0, tnt, tntc, ctx) }
    MapLit(kexprs, vexprs) => { return expr_bad_list(kexprs, 0, tnt, tntc, ctx) + expr_bad_list(vexprs, 0, tnt, tntc, ctx) }
    IndexAcc(cont, idx) => { return expr_bad(cont, tnt, tntc, ctx) + expr_bad(idx, tnt, tntc, ctx) }
    FieldAcc(rec, fname) => { return expr_bad(rec, tnt, tntc, ctx) }
    IntLit(v) => { return 0 }
    DecLit(v) => { return 0 }
    StrLit(sv) => { return 0 }
    BoolLit(bv) => { return 0 }
    Prog(ss) => { return 0 }
    Let(nm, x) => { return 0 }
    Quar(bd) => { return 0 }
    Priv(bd) => { return 0 }
    Commit(bd) => { return 0 }
    Using(caps, bd) => { return 0 }
    FnDef(fname, ps, body) => { return 0 }
    Ret(e2) => { return 0 }
    If(c, tb, eb) => { return 0 }
    While(c, wb) => { return 0 }
    Asgn(nm, x) => { return 0 }
    TypeDecl(tname, vnames, ptypes) => { return 0 }
    Match(scrut, arms) => { return 0 }
    Import(mname) => { return 0 }
    Grant(names, mods) => { return 0 }
    Budget(n) => { return 0 }
    Allow(kinds) => { return 0 }
  }
}

fn expr_bad_list(xs, i, tnt, tntc, ctx) {
  if i >= len(xs) { return 0 } else { return expr_bad(xs[i], tnt, tntc, ctx) + expr_bad_list(xs, i + 1, tnt, tntc, ctx) }
}

# --- statement walk, threading taint state + context --------------------
# `att` = whether authority has been attenuated by an enclosing `using` (0/1);
# `avail` = the currently-available capability set (meaningful only when att=1).
fn check_stmts(ss, i, st, ctx, env, att, avail, seen) {
  if i >= len(ss) {
    return st
  } else {
    match check_stmt(ss[i], st, ctx, env, att, avail, seen) {
      St(t, c, f, r, b, l) => { return check_stmts(ss, i + 1, St(t, c, f, r, b, l), ctx, env, att, avail, seen) }
    }
  }
}

# Walk each match arm's body, threading state (arms are alternatives, so a
# violation in ANY arm counts; taint threads sequentially — a sound over-approx).
fn check_arms(arms, i, st, ctx, env, att, avail, seen) {
  if i >= len(arms) {
    return st
  } else {
    match check_stmts(arms[i].body, 0, st, ctx, env, att, avail, seen) {
      St(t, c, f, r, b, l) => { return check_arms(arms, i + 1, St(t, c, f, r, b, l), ctx, env, att, avail, seen) }
    }
  }
}

# --- context-sensitive fn-body checking ---------------------------------
fn find_fn_params(ss, nm, i) {
  if i >= len(ss) {
    return []
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if fname == nm { return ps } else { return find_fn_params(ss, nm, i + 1) }
      }
      _ => { return find_fn_params(ss, nm, i + 1) }
    }
  }
}

fn find_fn_body(ss, nm, i) {
  if i >= len(ss) {
    return []
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if fname == nm { return body } else { return find_fn_body(ss, nm, i + 1) }
      }
      _ => { return find_fn_body(ss, nm, i + 1) }
    }
  }
}

# The params tainted at this call site (param i tainted iff arg i is tainted).
fn bind_params(ps, ar, i, acc, tnt, ft, rt, smap) {
  if i >= len(ps) {
    return acc
  } else {
    if i < len(ar) {
      if taint_of(ar[i], tnt, ft, rt, smap) { return bind_params(ps, ar, i + 1, append(acc, ps[i]), tnt, ft, rt, smap) } else { return bind_params(ps, ar, i + 1, acc, tnt, ft, rt, smap) }
    } else {
      return bind_params(ps, ar, i + 1, acc, tnt, ft, rt, smap)
    }
  }
}

# Check a called fn's BODY in the CALLER's context, params bound to arg-taints,
# recursion-guarded by `seen`. Reuses check_stmts, so it catches everything the
# top-level check does INSIDE the body: sink placement, fetch/extract placement,
# irreversible-in-commit, branch/loop-on-tainted, attenuation — the discipline /
# implicit-flow rules the injection-only leakset does not cover.
# The tainted TOP-LEVEL bindings (globals): a forward pass over the top-level `let`s. A
# function body that captures one of these must see it as tainted — otherwise a function
# could launder a tainted global straight to a sink (`fn f() { emit(u) }`), which the
# per-parameter analysis alone would miss (the params are clean, so the body looks clean).
fn tainted_globals(ss, i, tg, smap) {
  if i >= len(ss) {
    return tg
  } else {
    match ss[i] {
      Let(nm, e) => { if taint_of(e, tg, [], [], smap) { return tainted_globals(ss, i + 1, append(tg, nm), smap) } else { return tainted_globals(ss, i + 1, tg, smap) } }
      _ => { return tainted_globals(ss, i + 1, tg, smap) }
    }
  }
}
fn set_minus(xs, ys, i, acc) {
  if i >= len(xs) {
    return acc
  } else {
    if includes(ys, xs[i]) { return set_minus(xs, ys, i + 1, acc) } else { return set_minus(xs, ys, i + 1, append(acc, xs[i])) }
  }
}
fn fnbody_bad(nm, ar, tnt, ft, rt, ctx, env, att, avail, seen) {
  if includes(seen, nm) {
    return 0
  } else {
    let bd = find_fn_body(env.ss, nm, 0)
    let params = find_fn_params(env.ss, nm, 0)
    # body sees: tainted params (per call site) + tainted globals it captures (params shadow globals)
    let btnt = concat(bind_params(params, ar, 0, [], tnt, ft, rt, env.smap), set_minus(env.tglobals, params, 0, []))
    match check_stmts(bd, 0, St(btnt, [], [], [], 0, 0), ctx, env, att, avail, append(seen, nm)) {
      St(t, c, f, r, b, l) => { return b }
    }
  }
}

# first_bl — carry the FIRST located trust-violation line (0 = none). Pure side
# channel: it never touches the `bad` count, so the SAFE/UNSAFE verdict is unchanged.
fn first_bl(bl, viol, ln) {
  if bl != 0 { return bl } else { if viol > 0 { return ln } else { return 0 } }
}
fn check_stmt(nd, st, ctx, env, att, avail, seen) {
  match st {
    St(tnt, tntc, ft, rt, bad, bl) => {
      match nd {
        Let(nm, e) => {
          let b2 = bad + expr_bad(e, tnt, tntc, ctx) + leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen)
          match bind(nm, e, tnt, tntc, ft, rt, env.smap) {
            St(t2, c2, f2, r2, z) => { return St(t2, c2, f2, r2, b2, bl) }
          }
        }
        Asgn(nm, e) => {
          let b2 = bad + expr_bad(e, tnt, tntc, ctx) + leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen)
          match bind(nm, e, tnt, tntc, ft, rt, env.smap) {
            St(t2, c2, f2, r2, z) => { return St(t2, c2, f2, r2, b2, bl) }
          }
        }
        Quar(bd) => { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, bad, bl), "quar", env, att, avail, seen) }
        Priv(bd) => {
          let opened = bad + b2i(ctx == "quar")  # privileged inside quarantined
          return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened, bl), "priv", env, att, avail, seen)
        }
        Commit(bd) => {
          let opened = bad + b2i(ctx == "quar")  # commit inside quarantined
          return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened, bl), "commit", env, att, avail, seen)
        }
        Using(caps, bd) => {
          # attenuate authority: narrow the available set (intersect if already
          # attenuated, else these caps). `using` is a privileged-class scope and
          # can't be opened in quarantined; named caps must be granted.
          let opened = bad + b2i(ctx == "quar") + caps_bad(caps, 0, env)
          let inner = "priv"
          if ctx == "commit" {
            if att { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened, bl), "commit", env, true, intersect(caps, avail, 0, []), seen) } else { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened, bl), "commit", env, true, caps, seen) }
          } else {
            if att { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened, bl), inner, env, true, intersect(caps, avail, 0, []), seen) } else { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened, bl), inner, env, true, caps, seen) }
          }
        }
        Call(nm, ar, ln) => {
          let argctx = expr_bad_list(ar, 0, tnt, tntc, ctx)
          if is_sink(nm, env) {
            let notpriv = b2i(is_priv_class(ctx) == false)  # sink must be in privileged-class
            let tainted = b2i(taint_any(ar, tnt, ft, rt, env.smap, 0))  # sink args must be trusted
            let notcommit = b2i(is_irrev(nm, env) and ctx != "commit")  # irreversible effect needs commit
            let kbad = kind_bad(nm, env)  # effect kind must be allowed by policy
            let attbad = b2i(att and includes(avail, nm) == false)  # capability attenuated away by `using`
            let viol = argctx + notpriv + tainted + notcommit + kbad + attbad + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)
            return St(tnt, tntc, ft, rt, bad + viol, first_bl(bl, viol, ln))
          } else {
            # non-sink: builtin / user-fn call. leak_bad(nd) checks a called
            # user-fn's body context-sensitively (discipline + implicit-flow).
            let viol = argctx + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)
            return St(tnt, tntc, ft, rt, bad + viol, first_bl(bl, viol, ln))
          }
        }
        If(c, tb, eb) => {
          let cbad = expr_bad(c, tnt, tntc, ctx) + b2i(taint_of(c, tnt, ft, rt, env.smap)) + leak_bad(c, tnt, ft, rt, ctx, env, att, avail, seen)  # no branch on tainted
          match check_stmts(tb, 0, St(tnt, tntc, ft, rt, bad + cbad, bl), ctx, env, att, avail, seen) {
            St(t2, c2, f2, r2, b2, l2) => { return check_stmts(eb, 0, St(t2, c2, f2, r2, b2, l2), ctx, env, att, avail, seen) }
          }
        }
        While(c, wb) => {
          let cbad = expr_bad(c, tnt, tntc, ctx) + b2i(taint_of(c, tnt, ft, rt, env.smap)) + leak_bad(c, tnt, ft, rt, ctx, env, att, avail, seen)  # no loop on tainted
          return check_stmts(wb, 0, St(tnt, tntc, ft, rt, bad + cbad, bl), ctx, env, att, avail, seen)
        }
        Match(scrut, arms, ln) => {
          # no match on tainted data; THEN walk each arm's body (a sink/violation
          # inside an arm must be caught — was a soundness hole).
          let sbad = expr_bad(scrut, tnt, tntc, ctx) + b2i(taint_of(scrut, tnt, ft, rt, env.smap)) + leak_bad(scrut, tnt, ft, rt, ctx, env, att, avail, seen)
          return check_arms(arms, 0, St(tnt, tntc, ft, rt, bad + sbad, first_bl(bl, sbad, ln)), ctx, env, att, avail, seen)
        }
        Ret(e) => { return St(tnt, tntc, ft, rt, bad + expr_bad(e, tnt, tntc, ctx) + leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        Fetch(src) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        Extract(ty, e, conf) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        Bin(op, l, r) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        RecLit(fnames, fvals) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        FieldAcc(rec, fname) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        ListLit(elems) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        MapLit(kexprs, vexprs) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        IndexAcc(cont, idx) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        VarRef(nm) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen), bl) }
        IntLit(v) => { return St(tnt, tntc, ft, rt, bad, bl) }
        DecLit(v) => { return St(tnt, tntc, ft, rt, bad, bl) }
        StrLit(sv) => { return St(tnt, tntc, ft, rt, bad, bl) }
        BoolLit(bv) => { return St(tnt, tntc, ft, rt, bad, bl) }
        Prog(ss) => { return St(tnt, tntc, ft, rt, bad, bl) }
        FnDef(fname, ps, body) => {
          return St(tnt, tntc, ft, rt, bad, bl)  # bodies not inter-procedural here
        }
        TypeDecl(tname, vnames, ptypes) => { return St(tnt, tntc, ft, rt, bad, bl) }
        Import(mname) => { return St(tnt, tntc, ft, rt, bad, bl) }
        Grant(names, mods) => { return St(tnt, tntc, ft, rt, bad, bl) }
        Budget(n) => { return St(tnt, tntc, ft, rt, bad, bl) }
        Allow(kinds) => { return St(tnt, tntc, ft, rt, bad, bl) }
      }
    }
  }
}

## The TRUST pass: verify no tainted data reaches a sink, a control-flow decision,
## or a trusted position without crossing `extract` — through functions, blocks, and
## match arms. Returns a violation count (0 = safe on the trust axis).
## @param tree — the program `Prog` node
## @returns — the number of trust violations
## @pure
fn check_program(tree) {
  match tree {
    Prog(ss) => {
      let sm = build_smap(ss)
      let env = { sinks : collect_sinks(ss, 0, []), irrev : collect_irrev(ss, 0, []), kinds : collect_kinds(ss, 0, []), allowed : find_allow(ss, 0), haspolicy : has_allow(ss, 0), smap : sm, ss : ss, tglobals : tainted_globals(ss, 0, [], sm) }
      return check_stmts(ss, 0, St([], [], [], [], 0, 0), "top", env, false, [], [])
    }
    Let(nm, e) => { return St([], [], [], [], 0, 0) }
    Quar(bd) => { return St([], [], [], [], 0, 0) }
    Priv(bd) => { return St([], [], [], [], 0, 0) }
    Commit(bd) => { return St([], [], [], [], 0, 0) }
    Using(caps, bd) => { return St([], [], [], [], 0, 0) }
    Fetch(src) => { return St([], [], [], [], 0, 0) }
    Extract(ty, e, conf) => { return St([], [], [], [], 0, 0) }
    Call(nm, ar) => { return St([], [], [], [], 0, 0) }
    VarRef(nm) => { return St([], [], [], [], 0, 0) }
    IntLit(v) => { return St([], [], [], [], 0, 0) }
    DecLit(v) => { return St([], [], [], [], 0, 0) }
    FnDef(fname, ps, body) => { return St([], [], [], [], 0, 0) }
    Ret(e) => { return St([], [], [], [], 0, 0) }
    If(c, tb, eb) => { return St([], [], [], [], 0, 0) }
    While(c, wb) => { return St([], [], [], [], 0, 0) }
    Asgn(nm, e) => { return St([], [], [], [], 0, 0) }
    Bin(op, l, r) => { return St([], [], [], [], 0, 0) }
    RecLit(fnames, fvals) => { return St([], [], [], [], 0, 0) }
    FieldAcc(rec, fname) => { return St([], [], [], [], 0, 0) }
    ListLit(elems) => { return St([], [], [], [], 0, 0) }
    MapLit(kexprs, vexprs) => { return St([], [], [], [], 0, 0) }
    IndexAcc(cont, idx) => { return St([], [], [], [], 0, 0) }
    TypeDecl(tname, vnames, ptypes) => { return St([], [], [], [], 0, 0) }
    Match(scrut, arms) => { return St([], [], [], [], 0, 0) }
    Import(mname) => { return St([], [], [], [], 0, 0) }
    Grant(names, mods) => { return St([], [], [], [], 0, 0) }
    StrLit(sv) => { return St([], [], [], [], 0, 0) }
    BoolLit(bv) => { return St([], [], [], [], 0, 0) }
    Budget(n) => { return St([], [], [], [], 0, 0) }
    Allow(kinds) => { return St([], [], [], [], 0, 0) }
  }
}

# ================= COST AXIS (second consequence axis) =================
# Static worst-case single-execution cost bound, mirroring ondos/cost.py:
# sequences SUM, if/match take MAX over branches, `while` with any cost is
# unbounded, an effect costs its capability's cost + its args, a user-fn call
# costs its body, recursion costs INF (via a `vis` visiting guard — a sound
# over-approximation; the Python checker's two-eval fixpoint is more precise for
# base-case-only-effect recursion, a documented divergence). Enforced only when
# the program declares `budget N`.
fn cost_inf() { return 1000000000 }

fn imax(a, b) {
  if a > b { return a } else { return b }
}

# string -> int (for budget / cost values, which arrive as INT-token strings)
fn dig_val(c) { return index_of("0123456789", c) }

fn parse_int(s) { return parse_int_loop(s, 0, 0) }

fn parse_int_loop(s, i, acc) {
  if i >= len(s) { return acc } else { return parse_int_loop(s, i + 1, acc * 10 + dig_val(substring(s, i, i + 1))) }
}

# cost of one effect from its grant modifiers (the int after "cost", default 1)
fn mods_cost(mods, i) {
  if i >= len(mods) {
    return 1
  } else {
    if mods[i] == "cost" { return parse_int(mods[i + 1]) } else { return mods_cost(mods, i + 1) }
  }
}

fn add_costs(names, mods, j, acc) {
  if j >= len(names) {
    return acc
  } else {
    if is_effect_mods(mods[j]) { return add_costs(names, mods, j + 1, append(acc, mods_cost(mods[j], 0))) } else { return add_costs(names, mods, j + 1, acc) }
  }
}

# effect costs, parallel to collect_sinks' names (same effect-filtering order).
fn collect_costs(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Grant(names, mods) => { return collect_costs(ss, i + 1, add_costs(names, mods, 0, acc)) }
      _ => { return collect_costs(ss, i + 1, acc) }
    }
  }
}

fn collect_fnames(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => { return collect_fnames(ss, i + 1, append(acc, fname)) }
      _ => { return collect_fnames(ss, i + 1, acc) }
    }
  }
}

fn collect_fbodies(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => { return collect_fbodies(ss, i + 1, append(acc, body)) }
      _ => { return collect_fbodies(ss, i + 1, acc) }
    }
  }
}

fn find_budget(ss, i) {
  if i >= len(ss) {
    return 0 - 1
  } else {
    match ss[i] {
      Budget(n) => { return parse_int(n) }
      _ => { return find_budget(ss, i + 1) }
    }
  }
}

fn cost_expr(e, cx, vis) {
  match e {
    Call(nm, ar) => { return cost_call(nm, ar, cx, vis) }
    Bin(op, l, r) => { return cost_expr(l, cx, vis) + cost_expr(r, cx, vis) }
    Extract(ty, inner, conf) => { return cost_expr(inner, cx, vis) }
    RecLit(fnames, fvals) => { return cost_expr_list(fvals, 0, cx, vis) }
    ListLit(elems) => { return cost_expr_list(elems, 0, cx, vis) }
    MapLit(kexprs, vexprs) => { return cost_expr_list(kexprs, 0, cx, vis) + cost_expr_list(vexprs, 0, cx, vis) }
    IndexAcc(cont, idx) => { return cost_expr(cont, cx, vis) + cost_expr(idx, cx, vis) }
    FieldAcc(rec, fname) => { return cost_expr(rec, cx, vis) }
    _ => { return 0 }
  }
}

fn cost_expr_list(xs, i, cx, vis) {
  if i >= len(xs) { return 0 } else { return cost_expr(xs[i], cx, vis) + cost_expr_list(xs, i + 1, cx, vis) }
}

# A call: effect -> capability cost + args; user fn -> body cost; builtin/unknown
# -> args' cost. `vis` is the recursion-assumption map (record {names, vals});
# a recursive re-entry returns the current assumption, and a fresh fn is resolved
# by the two-eval cost fixpoint (mirrors ondos/cost.py: a1 assuming recursion
# costs 0, a2 assuming it costs a1; if they agree a1 is exact — a base-case-only
# effect fires once -> finite — else an effect on the recursive path -> INF).
fn cost_call(nm, ar, cx, vis) {
  let ac = cost_expr_list(ar, 0, cx, vis)
  let ai = find_index(vis.names, nm)
  if ai >= 0 {
    return ac + vis.vals[ai]  # recursive re-entry: current assumption
  } else {
    let fi = find_index(cx.fnames, nm)
    if fi >= 0 {
      let vis1 = { names : concat([nm], vis.names), vals : concat([0], vis.vals) }
      let b1 = cost_stmts(cx.fbodies[fi], 0, cx, vis1)
      let vis2 = { names : concat([nm], vis.names), vals : concat([b1], vis.vals) }
      let b2 = cost_stmts(cx.fbodies[fi], 0, cx, vis2)
      if b1 == b2 { return ac + b1 } else { return ac + cost_inf() }
    } else {
      let ci = find_index(cx.cnames, nm)
      if ci >= 0 { return ac + cx.ccosts[ci] } else { return ac }
    }
  }
}

fn max_arms(arms, i, cx, vis) {
  if i >= len(arms) { return 0 } else { return imax(cost_stmts(arms[i].body, 0, cx, vis), max_arms(arms, i + 1, cx, vis)) }
}

fn cost_stmt(nd, cx, vis) {
  match nd {
    Let(nm, e) => { return cost_expr(e, cx, vis) }
    Asgn(nm, e) => { return cost_expr(e, cx, vis) }
    Call(nm, ar) => { return cost_call(nm, ar, cx, vis) }
    Ret(e) => { return cost_expr(e, cx, vis) }
    Quar(bd) => { return cost_stmts(bd, 0, cx, vis) }
    Priv(bd) => { return cost_stmts(bd, 0, cx, vis) }
    Commit(bd) => { return cost_stmts(bd, 0, cx, vis) }
    Using(caps, bd) => { return cost_stmts(bd, 0, cx, vis) }
    If(c, tb, eb) => { return cost_expr(c, cx, vis) + imax(cost_stmts(tb, 0, cx, vis), cost_stmts(eb, 0, cx, vis)) }
    While(c, wb) => {
      if cost_expr(c, cx, vis) > 0 or cost_stmts(wb, 0, cx, vis) > 0 { return cost_inf() } else { return 0 }
    }
    Match(scrut, arms) => { return cost_expr(scrut, cx, vis) + max_arms(arms, 0, cx, vis) }
    _ => { return cost_expr(nd, cx, vis) }
  }
}

fn cost_stmts(ss, i, cx, vis) {
  if i >= len(ss) { return 0 } else { return cost_stmt(ss[i], cx, vis) + cost_stmts(ss, i + 1, cx, vis) }
}

# Cost verdict: 0 = ok / not enforced, 1 = budget exceeded. Only enforced when a
# `budget N` is declared (else cost is representational, matching Python).
## The COST pass: if the program declares a `budget`, verify the static worst-case
## cost (sequences sum, branches take the max, recursion is bounded) stays within it.
## @param tree — the program `Prog` node
## @returns — 1 if the budget is exceeded, else 0
## @pure
fn cost_check(tree) {
  match tree {
    Prog(ss) => {
      let bud = find_budget(ss, 0)
      if bud < 0 {
        return 0
      } else {
        let cx = { fnames : collect_fnames(ss, 0, []), fbodies : collect_fbodies(ss, 0, []), cnames : collect_sinks(ss, 0, []), ccosts : collect_costs(ss, 0, []) }
        if cost_stmts(ss, 0, cx, { names : [], vals : [] }) > bud { return 1 } else { return 0 }
      }
    }
    _ => { return 0 }
  }
}

# ================= CONFIDENCE AXIS (fourth consequence axis) =============
# Every value carries a confidence FLOOR 0-100 (default 100 = certain).
# `extract<T>(e) confidence N` SETS the floor to N; confidence otherwise flows by
# MIN (least-confident wins) through operators/containers. An effect declared
# `grant publish confidence 80` requires every argument's floor >= 80. A separate
# pass (like cost) with its own Cst state, so no St ripple. Enforced per effect
# call (default requirement 0 = none, so unconstrained programs are unaffected).
fn imin(a, b) {
  if a < b { return a } else { return b }
}

# required confidence of an effect from its `confidence N` modifier (default 0).
fn mods_creq(mods, i) {
  if i >= len(mods) {
    return 0
  } else {
    if mods[i] == "confidence" { return parse_int(mods[i + 1]) } else { return mods_creq(mods, i + 1) }
  }
}

fn add_creq(names, mods, j, acc) {
  if j >= len(names) {
    return acc
  } else {
    if is_effect_mods(mods[j]) { return add_creq(names, mods, j + 1, append(acc, mods_creq(mods[j], 0))) } else { return add_creq(names, mods, j + 1, acc) }
  }
}

# required confidences, parallel to collect_sinks' names.
fn collect_creq(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Grant(names, mods) => { return collect_creq(ss, i + 1, add_creq(names, mods, 0, acc)) }
      _ => { return collect_creq(ss, i + 1, acc) }
    }
  }
}

# The confidence floor of an expression (MIN propagation; extract SETS it).
# Confidence floor of an expr. Interprocedural: a call's confidence is the MIN
# over the args at FLOWING positions (params that reach the return — reusing the
# taint flowset in rq), default 100 — so a fn that drops/ignores a low-confidence
# arg returns high confidence. (Residual: an `extract confidence N` INSIDE a fn
# body isn't captured by the taint flowset — a narrow safe-direction over-count.)
# --- CONFIDENCE-OF-RETURN (cret) --------------------------------------------
# The confidence floor a fn's return carries from extracts INSIDE its body,
# independent of its arguments (params are treated as unconstrained = 100). This
# is the confidence-axis dual of `aret`: without it, `let r = f()` where f returns
# `extract<T>(..) confidence 50` would see r as confidence 100, letting a
# low-confidence value slip past a sink's floor through a function boundary.
fn hundreds(n, acc) {
  if n <= 0 { return acc } else { return hundreds(n - 1, append(acc, 100)) }
}

fn cret_lookup(nm, rq) {
  let idx = find_index(rq.fnames, nm)
  if idx >= 0 {
    if idx < len(rq.cret) { return rq.cret[idx] } else { return 100 }
  } else {
    return 100
  }
}

fn cret_arms(arms, i, cn, cv, rq) {
  if i >= len(arms) { return 100 } else { return imin(cret_body(arms[i].body, 0, cn, cv, rq), cret_arms(arms, i + 1, cn, cv, rq)) }
}

fn tail_from(xs, i) {
  if i >= len(xs) { return [] } else { return concat([xs[i]], tail_from(xs, i + 1)) }
}
fn cret_body(body, i, cn, cv, rq) {
  if i >= len(body) {
    return 100
  } else {
    match body[i] {
      Let(nm, e) => { return cret_body(body, i + 1, concat([nm], cn), concat([conf_of(e, cn, cv, rq)], cv), rq) }
      Asgn(nm, e) => { return cret_body(body, i + 1, concat([nm], cn), concat([conf_of(e, cn, cv, rq)], cv), rq) }
      Ret(e) => { return imin(conf_of(e, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      If(c, tb, eb) => { return imin(imin(cret_body(tb, 0, cn, cv, rq), cret_body(eb, 0, cn, cv, rq)), cret_body(body, i + 1, cn, cv, rq)) }
      While(c, wb) => { return imin(cret_body(wb, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      Match(scrut, arms) => { return imin(cret_arms(arms, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      # quarantined/privileged/commit/using run unconditionally and LEAK their let-bindings
      # to the enclosing scope, so flatten the block into the continuation — otherwise a
      # value extracted (with a confidence floor) inside the block looks default-confidence
      # to a later `return`, laundering a low floor out of the function.
      Quar(bd) => { return cret_body(concat(bd, tail_from(body, i + 1)), 0, cn, cv, rq) }
      Priv(bd) => { return cret_body(concat(bd, tail_from(body, i + 1)), 0, cn, cv, rq) }
      Commit(bd) => { return cret_body(concat(bd, tail_from(body, i + 1)), 0, cn, cv, rq) }
      Using(caps, bd) => { return cret_body(concat(bd, tail_from(body, i + 1)), 0, cn, cv, rq) }
      _ => { return cret_body(body, i + 1, cn, cv, rq) }
    }
  }
}

fn build_cret(ss, i, acc, rq) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, body) => { return build_cret(ss, i + 1, append(acc, cret_body(body, 0, [], [], rq)), rq) }
      _ => { return build_cret(ss, i + 1, acc, rq) }
    }
  }
}

fn cret_eq(a, b, i) {
  if i >= len(a) {
    return true
  } else {
    if a[i] == b[i] { return cret_eq(a, b, i + 1) } else { return false }
  }
}

# Fixpoint (monotone DECREASE): a fn returning another fn's result only learns the
# lower floor once that callee's cret is known. Confidence only drops, so it converges.
fn build_cret_fix(ss, fnames, prev) {
  let rq = { names : [], reqs : [], fnames : fnames, flowset : [], cret : prev }
  let next = build_cret(ss, 0, [], rq)
  if len(next) == len(prev) and cret_eq(next, prev, 0) { return next } else { return build_cret_fix(ss, fnames, next) }
}

fn conf_of(e, cn, cv, rq) {
  match e {
    Extract(ty, inner, conf) => { return parse_int(conf) }
    VarRef(nm) => {
      let idx = find_index(cn, nm)
      if idx >= 0 { return cv[idx] } else { return 100 }
    }
    Bin(op, l, r) => { return imin(conf_of(l, cn, cv, rq), conf_of(r, cn, cv, rq)) }
    Call(nm, ar) => {
      if includes(rq.fnames, nm) { return imin(conf_flow_min(ar, nm, 0, cn, cv, rq), cret_lookup(nm, rq)) } else { return conf_min_list(ar, 0, cn, cv, rq) }
    }
    RecLit(fnames, fvals) => { return conf_min_list(fvals, 0, cn, cv, rq) }
    ListLit(elems) => { return conf_min_list(elems, 0, cn, cv, rq) }
    MapLit(kexprs, vexprs) => { return imin(conf_min_list(kexprs, 0, cn, cv, rq), conf_min_list(vexprs, 0, cn, cv, rq)) }
    IndexAcc(cont, idx2) => { return conf_of(cont, cn, cv, rq) }
    FieldAcc(rec, fname) => { return conf_of(rec, cn, cv, rq) }
    _ => { return 100 }
  }
}

fn conf_min_list(xs, i, cn, cv, rq) {
  if i >= len(xs) { return 100 } else { return imin(conf_of(xs[i], cn, cv, rq), conf_min_list(xs, i + 1, cn, cv, rq)) }
}

# MIN over the args at FLOWING param positions of fn `nm` (default 100).
fn conf_flow_min(ar, nm, i, cn, cv, rq) {
  if i >= len(ar) {
    return 100
  } else {
    if includes(rq.flowset, nm + "#" + i) { return imin(conf_of(ar[i], cn, cv, rq), conf_flow_min(ar, nm, i + 1, cn, cv, rq)) } else { return conf_flow_min(ar, nm, i + 1, cn, cv, rq) }
  }
}

# violations from an effect's args: each floor must be >= the required floor.
fn conf_args_bad(ar, i, req, cn, cv, rq) {
  if i >= len(ar) { return 0 } else { return b2i(conf_of(ar[i], cn, cv, rq) < req) + conf_args_bad(ar, i + 1, req, cn, cv, rq) }
}

# The required-confidence of an effect (rq bundles the parallel name/req lists in
# a record — a bare-list param loses its element type through the mutual
# recursion, so field access on a record keeps the index typed as int).
fn req_of(nm, rq) {
  let ri = find_index(rq.names, nm)
  if ri >= 0 { return rq.reqs[ri] } else { return 0 }
}

fn conf_stmt(nd, cst, rq) {
  match cst {
    Cst(cn, cv, bad) => {
      match nd {
        # bind: newest floor prepended so find_index sees it first (rebind shadow)
        Let(nm, e) => { return Cst(concat([nm], cn), concat([conf_of(e, cn, cv, rq)], cv), bad) }
        Asgn(nm, e) => { return Cst(concat([nm], cn), concat([conf_of(e, cn, cv, rq)], cv), bad) }
        Call(nm, ar) => {
          if includes(rq.names, nm) { return Cst(cn, cv, bad + conf_args_bad(ar, 0, req_of(nm, rq), cn, cv, rq)) } else { return Cst(cn, cv, bad) }
        }
        Quar(bd) => { return conf_stmts(bd, 0, Cst(cn, cv, bad), rq) }
        Priv(bd) => { return conf_stmts(bd, 0, Cst(cn, cv, bad), rq) }
        Commit(bd) => { return conf_stmts(bd, 0, Cst(cn, cv, bad), rq) }
        Using(caps, bd) => { return conf_stmts(bd, 0, Cst(cn, cv, bad), rq) }
        If(c, tb, eb) => {
          match conf_stmts(tb, 0, Cst(cn, cv, bad), rq) {
            Cst(cn2, cv2, b2) => { return conf_stmts(eb, 0, Cst(cn2, cv2, b2), rq) }
          }
        }
        While(c, wb) => { return conf_stmts(wb, 0, Cst(cn, cv, bad), rq) }
        Match(scrut, arms) => { return conf_arms(arms, 0, Cst(cn, cv, bad), rq) }
        _ => { return Cst(cn, cv, bad) }
      }
    }
  }
}

fn conf_arms(arms, i, cst, rq) {
  if i >= len(arms) {
    return cst
  } else {
    match conf_stmts(arms[i].body, 0, cst, rq) {
      Cst(cn, cv, b) => { return conf_arms(arms, i + 1, Cst(cn, cv, b), rq) }
    }
  }
}

fn conf_stmts(ss, i, cst, rq) {
  if i >= len(ss) {
    return cst
  } else {
    match conf_stmt(ss[i], cst, rq) {
      Cst(cn, cv, b) => { return conf_stmts(ss, i + 1, Cst(cn, cv, b), rq) }
    }
  }
}

## The CONFIDENCE pass: every value carries a certainty floor (0–100) that flows by
## MIN; verify each sink argument meets the sink's required floor, propagating the
## floor across function returns (`cret`).
## @param tree — the program `Prog` node
## @returns — 1 if any sink receives an under-confident argument, else 0
## @pure
fn conf_check(tree) {
  match tree {
    Prog(ss) => {
      let sm = build_smap(ss)
      let cret = build_cret_fix(ss, sm.names, hundreds(len(sm.names), []))
      let rq = { names : collect_sinks(ss, 0, []), reqs : collect_creq(ss, 0, []), fnames : sm.names, flowset : sm.flowset, cret : cret }
      match conf_stmts(ss, 0, Cst([], [], 0), rq) {
        Cst(cn, cv, b) => {
          if b > 0 { return 1 } else { return 0 }
        }
      }
    }
    _ => { return 0 }
  }
}

# --- import resolution: flatten `import`ed modules ahead of the program, so the
# checker analyzes the WHOLE program. A sink hidden in an imported module must never
# escape analysis (else splitting an app into modules could launder taint past the
# checker). Mirrors the compiler's resolve_all_c. ---
type IRc = IRc(loaded, defs)
fn prog_stmts(tree) { match tree { Prog(ss) => { return ss } _ => { return [tree] } } }
fn collect_imports(stmts, i, loaded, defs) {
  if i >= len(stmts) { return IRc(loaded, defs) }
  else {
    match stmts[i] {
      Import(m) => {
        if includes(loaded, m) { return collect_imports(stmts, i + 1, loaded, defs) }
        else {
          let modstmts = prog_stmts(parse_program(lex(loadSource(m))))
          match collect_imports(modstmts, 0, append(loaded, m), defs) {
            IRc(loaded2, defs2) => { return collect_imports(stmts, i + 1, loaded2, concat(defs2, modstmts)) }
          }
        }
      }
      _ => { return collect_imports(stmts, i + 1, loaded, defs) }
    }
  }
}
fn resolve_all(mainsrc) {
  let mainstmts = prog_stmts(parse_program(lex(mainsrc)))
  match collect_imports(mainstmts, 0, [], []) {
    IRc(loaded, defs) => { return concat(defs, mainstmts) }
  }
}

# --- well-formedness: never report SAFE for a program that is not even valid ----
# The safety checker answers "is this injection-safe"; it must not answer SAFE for a
# program with an undefined name, a call to an ungranted/undefined function, or a
# wrong-arity call — errors that otherwise slip through to a raw C compiler error.
# This runs on the fully import-resolved program: it collects every declared name
# (grants, fns + params, type constructors, lets, match binds) and flags the first
# use of a name that is neither declared nor a native builtin, plus arity mismatches
# on user fns. It is a program-wide OVER-approximation of "declared" (not per-scope),
# so it never rejects a valid program; per-scope resolution and type checking are
# future increments. Returns "" when well-formed, else the first diagnostic.
fn wf_builtin(nm) {
  return nm == "len" or nm == "append" or nm == "has_key" or nm == "get_or"
      or nm == "keys" or nm == "values" or nm == "substring" or nm == "index_of"
      or nm == "contains" or nm == "starts_with" or nm == "ends_with"
      or nm == "to_upper" or nm == "to_lower" or nm == "trim"
      or nm == "replace" or nm == "split" or nm == "loadSource"
      or nm == "abs" or nm == "min" or nm == "max" or nm == "mod" or nm == "concat"
      or nm == "writeFile" or nm == "listDir" or nm == "makeDir" or nm == "fileExists"
      or nm == "readPath" or nm == "getEnv" or nm == "runCmd" or nm == "int_to_str"
      or nm == "to_dec" or nm == "to_int"
}

fn wf_decl_arms(arms, i, acc) {
  if i >= len(arms) { return acc } else { return wf_decl_arms(arms, i + 1, wf_decl_stmts(arms[i].body, 0, concat(acc, arms[i].binds))) }
}
fn wf_decl_stmts(body, i, acc) {
  if i >= len(body) {
    return acc
  } else {
    match body[i] {
      Grant(names, mods) => { return wf_decl_stmts(body, i + 1, concat(acc, names)) }
      TypeDecl(tname, vnames, ptypes) => { return wf_decl_stmts(body, i + 1, concat(append(acc, tname), vnames)) }
      FnDef(fname, ps, fbody) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(fbody, 0, concat(append(acc, fname), ps))) }
      Let(nm, e) => { return wf_decl_stmts(body, i + 1, append(acc, nm)) }
      Asgn(nm, e) => { return wf_decl_stmts(body, i + 1, append(acc, nm)) }
      If(c, tb, eb) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(eb, 0, wf_decl_stmts(tb, 0, acc))) }
      While(c, wb) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(wb, 0, acc)) }
      Quar(bd) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(bd, 0, acc)) }
      Priv(bd) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(bd, 0, acc)) }
      Commit(bd) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(bd, 0, acc)) }
      Using(caps, bd) => { return wf_decl_stmts(body, i + 1, wf_decl_stmts(bd, 0, acc)) }
      Match(scrut, arms) => { return wf_decl_stmts(body, i + 1, wf_decl_arms(arms, 0, acc)) }
      _ => { return wf_decl_stmts(body, i + 1, acc) }
    }
  }
}

fn wf_known(nm, decls) { if includes(decls, nm) { return true } else { return wf_builtin(nm) } }

fn wf_call(nm, ar, ln, ss, decls, fnames) {
  if includes(fnames, nm) {
    let np = len(find_fn_params(ss, nm, 0))
    if len(ar) == np { return "" } else { return "line " + int_to_str(ln) + ": wrong number of arguments to '" + nm + "': expected " + int_to_str(np) + ", got " + int_to_str(len(ar)) }
  } else {
    if wf_known(nm, decls) { return "" } else { return "call to undefined function '" + nm + "'" }
  }
}

fn wf_exprs(ar, i, ss, decls, fnames) {
  if i >= len(ar) {
    return ""
  } else {
    let x = wf_expr(ar[i], ss, decls, fnames)
    if x != "" { return x } else { return wf_exprs(ar, i + 1, ss, decls, fnames) }
  }
}

fn wf_expr(e, ss, decls, fnames) {
  match e {
    VarRef(nm) => { if wf_known(nm, decls) { return "" } else { return "undefined name '" + nm + "'" } }
    Call(nm, ar, ln) => {
      let a = wf_call(nm, ar, ln, ss, decls, fnames)
      if a != "" { return a } else { return wf_exprs(ar, 0, ss, decls, fnames) }
    }
    Bin(op, l, r) => {
      let x = wf_expr(l, ss, decls, fnames)
      if x != "" { return x } else { return wf_expr(r, ss, decls, fnames) }
    }
    Extract(ty, e2, conf) => { return wf_expr(e2, ss, decls, fnames) }
    RecLit(rfn, fvals) => { return wf_exprs(fvals, 0, ss, decls, fnames) }
    ListLit(elems) => { return wf_exprs(elems, 0, ss, decls, fnames) }
    MapLit(kx, vx) => {
      let x = wf_exprs(kx, 0, ss, decls, fnames)
      if x != "" { return x } else { return wf_exprs(vx, 0, ss, decls, fnames) }
    }
    IndexAcc(cont, idx) => {
      let x = wf_expr(cont, ss, decls, fnames)
      if x != "" { return x } else { return wf_expr(idx, ss, decls, fnames) }
    }
    FieldAcc(rec, fname) => { return wf_expr(rec, ss, decls, fnames) }
    _ => { return "" }
  }
}

fn wf_arms(arms, i, ss, decls, fnames) {
  if i >= len(arms) {
    return ""
  } else {
    let x = wf_stmts(arms[i].body, 0, ss, decls, fnames)
    if x != "" { return x } else { return wf_arms(arms, i + 1, ss, decls, fnames) }
  }
}

fn wf_stmts(body, i, ss, decls, fnames) {
  if i >= len(body) {
    return ""
  } else {
    let here = wf_stmt(body[i], ss, decls, fnames)
    if here != "" { return here } else { return wf_stmts(body, i + 1, ss, decls, fnames) }
  }
}

fn wf_stmt(nd, ss, decls, fnames) {
  match nd {
    Let(nm, e) => { return wf_expr(e, ss, decls, fnames) }
    Asgn(nm, e) => { return wf_expr(e, ss, decls, fnames) }
    Ret(e) => { return wf_expr(e, ss, decls, fnames) }
    Call(nm, ar, ln) => {
      let a = wf_call(nm, ar, ln, ss, decls, fnames)
      if a != "" { return a } else { return wf_exprs(ar, 0, ss, decls, fnames) }
    }
    If(c, tb, eb) => {
      let x = wf_expr(c, ss, decls, fnames)
      if x != "" { return x } else {
        let y = wf_stmts(tb, 0, ss, decls, fnames)
        if y != "" { return y } else { return wf_stmts(eb, 0, ss, decls, fnames) }
      }
    }
    While(c, wb) => {
      let x = wf_expr(c, ss, decls, fnames)
      if x != "" { return x } else { return wf_stmts(wb, 0, ss, decls, fnames) }
    }
    Quar(bd) => { return wf_stmts(bd, 0, ss, decls, fnames) }
    Priv(bd) => { return wf_stmts(bd, 0, ss, decls, fnames) }
    Commit(bd) => { return wf_stmts(bd, 0, ss, decls, fnames) }
    Using(caps, bd) => { return wf_stmts(bd, 0, ss, decls, fnames) }
    Match(scrut, arms) => {
      let x = wf_expr(scrut, ss, decls, fnames)
      if x != "" { return x } else { return wf_arms(arms, 0, ss, decls, fnames) }
    }
    FnDef(fname, ps, fbody) => { return wf_stmts(fbody, 0, ss, decls, fnames) }
    _ => { return "" }
  }
}

fn wellformed(tree) {
  match tree {
    Prog(ss) => { return wf_stmts(ss, 0, ss, wf_decl_stmts(ss, 0, []), collect_fnames(ss, 0, [])) }
    _ => { return "" }
  }
}

# --- basic type checking: reject operations the runtime would fault on ----------
# Ondos is dynamically typed with coercion: `+` concatenates (`"x" + 1` = "x1"), and
# `==`/`and`/`or` accept anything — so those are NEVER flagged. This pass flags exactly
# the operations that FAULT at run time (all verified against the runtime):
#   - `-`/`*`/`/` on a non-number
#   - ordered comparison (`<`/`>`/`<=`/`>=`) across different scalar types
#   - calling / indexing / field-accessing the wrong shape (call a value, index a
#     record/scalar, field-access a list/scalar, or a record field that doesn't exist)
# It flags ONLY when a type is known. Types: scalars, "map", "list"/"list:<elem>",
# "rec"/"rec:|f|" (known fields), else "any" (unchecked). They come from literals, native
# builtins with a fixed return type (len->int, trim->str, split->list, ...), list-element
# record-field literals, USER-FN return types (the one type all a fn's returns agree on),
# and per-statement narrowing (a refine pass re-types `let x = xs[0]` / `r.a` / `g()` from
# its RHS). A VARIABLE is typed only when ALL its bindings in its scope agree; inference is
# scoped PER FUNCTION (names never merged across scopes). Params and any disagreement are
# `any`. So it never rejects a valid program (0 false positives across the 456-program
# corpus + the toolchain sources). Remaining edges: deep binding chains and a cross-fn
# return-type fixpoint (a fn returning another user fn's result stays `any`).
# Native builtins with a FIXED return type (verified against the runtime), so a value
# bound from one carries that type (`let n = len(xs)  n()` -> calling an int -> flagged).
fn tc_btype(nm) {
  if nm == "len" or nm == "index_of" or nm == "to_int" { return "int" } else {
    if nm == "to_dec" { return "dec" } else {
    if nm == "substring" or nm == "to_upper" or nm == "to_lower" or nm == "trim" or nm == "replace" { return "str" } else {
      if nm == "has_key" or nm == "contains" or nm == "starts_with" or nm == "ends_with" or nm == "fileExists" { return "bool" } else {
        if nm == "keys" or nm == "values" or nm == "split" or nm == "listDir" or nm == "append" { return "list" } else { return "any" }
      }
    }
  }
  }
}
# Structured type strings: scalars "int"/"str"/"bool", "map", "list" / "list:<elem>",
# "rec" / "rec:|f1=t1|f2=t2|" (known fields + coarse field types), and "any" (unchecked).
fn tc_isrec(t) { if t == "rec" { return true } else { return starts_with(t, "rec:") } }
fn tc_islist(t) { if t == "list" { return true } else { return starts_with(t, "list:") } }
fn tc_coarse(t) { if tc_isrec(t) { return "rec" } else { return t } }
fn tc_rec_has(t, f) { if t == "rec" { return true } else { return contains(t, "|" + f + "=") } }
fn tc_rec_ftype(t, f) {
  if tc_rec_has(t, f) == false { return "any" } else {
    if t == "rec" { return "any" } else {
      let k = "|" + f + "="
      let rest = substring(t, index_of(t, k) + len(k), len(t))
      return substring(rest, 0, index_of(rest, "|"))
    }
  }
}
fn tc_list_elem(t) { if starts_with(t, "list:") { return substring(t, 5, len(t)) } else { return "any" } }
fn tc_disp(t) {
  if t == "int" { return "a number" } else {
    if t == "dec" { return "a decimal" } else {
    if t == "str" { return "a string" } else {
      if t == "bool" { return "a bool" } else {
        if tc_islist(t) { return "a list" } else {
          if t == "map" { return "a map" } else { if tc_isrec(t) { return "a record" } else { return "a value" } }
        }
      }
    }
    }
  }
}
fn tc_recstr_s(fnames, fvals, i, acc) {
  if i >= len(fnames) { return acc } else { return tc_recstr_s(fnames, fvals, i + 1, acc + fnames[i] + "=" + tc_coarse(tc_shallow(fvals[i])) + "|") }
}
fn tc_recstr_e(fnames, fvals, i, acc, pairs, fnrets) {
  if i >= len(fnames) { return acc } else { return tc_recstr_e(fnames, fvals, i + 1, acc + fnames[i] + "=" + tc_coarse(tc_etype(fvals[i], pairs, fnrets)) + "|", pairs, fnrets) }
}
fn tc_allsame(elems, i, t) {
  if i >= len(elems) { return t } else { if tc_shallow(elems[i]) == t { return tc_allsame(elems, i + 1, t) } else { return "mixed" } }
}
fn tc_listty(elems) {
  if len(elems) == 0 {
    return "list"
  } else {
    let t0 = tc_shallow(elems[0])
    if t0 == "int" or t0 == "str" or t0 == "bool" {
      if tc_allsame(elems, 1, t0) == t0 { return "list:" + t0 } else { return "list" }
    } else {
      return "list"
    }
  }
}

# tc_shallow: the BASE type of an expression, resolving nothing (no var/fn lookup).
fn tc_shallow(e) {
  match e {
    IntLit(v) => { return "int" }
    DecLit(v) => { return "dec" }
    StrLit(sv) => { return "str" }
    BoolLit(bv) => { return "bool" }
    Call(nm, ar) => { return tc_btype(nm) }
    RecLit(rfn, fvals) => { return tc_recstr_s(rfn, fvals, 0, "rec:|") }
    ListLit(elems) => { return tc_listty(elems) }
    MapLit(kx, vx) => { return "map" }
    Bin(op, l, r) => {
      if op == "+" {
        if tc_shallow(l) == "int" and tc_shallow(r) == "int" { return "int" } else { if tc_shallow(l) == "dec" and tc_shallow(r) == "dec" { return "dec" } else { return "any" } }
      } else {
        if op == "/" { return "dec" } else { if (op == "-" or op == "*") and tc_shallow(l) == "dec" and tc_shallow(r) == "dec" { return "dec" } else { if op == "-" or op == "*" { return "int" } else { return "bool" } } }
      }
    }
    _ => { return "any" }
  }
}

fn tc_collect_arms(arms, i, acc) {
  if i >= len(arms) { return acc } else { return tc_collect_arms(arms, i + 1, tc_collect(arms[i].body, 0, acc)) }
}
fn tc_collect(body, i, acc) {
  if i >= len(body) {
    return acc
  } else {
    match body[i] {
      Let(nm, e) => { return tc_collect(body, i + 1, append(acc, { nm : nm, ty : tc_shallow(e), rhs : e })) }
      Asgn(nm, e) => { return tc_collect(body, i + 1, append(acc, { nm : nm, ty : tc_shallow(e), rhs : e })) }
      FnDef(fname, ps, fbody) => { return tc_collect(body, i + 1, acc) }
      If(c, tb, eb) => { return tc_collect(body, i + 1, tc_collect(eb, 0, tc_collect(tb, 0, acc))) }
      While(c, wb) => { return tc_collect(body, i + 1, tc_collect(wb, 0, acc)) }
      Quar(bd) => { return tc_collect(body, i + 1, tc_collect(bd, 0, acc)) }
      Priv(bd) => { return tc_collect(body, i + 1, tc_collect(bd, 0, acc)) }
      Commit(bd) => { return tc_collect(body, i + 1, tc_collect(bd, 0, acc)) }
      Using(caps, bd) => { return tc_collect(body, i + 1, tc_collect(bd, 0, acc)) }
      Match(scrut, arms) => { return tc_collect(body, i + 1, tc_collect_arms(arms, 0, acc)) }
      _ => { return tc_collect(body, i + 1, acc) }
    }
  }
}

# Refine pass: an "any" binding is re-typed by resolving its RHS against the base
# pairs (so `let x = xs[0]` / `let x = r.a` / `let x = g()` carry the narrowed type).
# Only lifts any -> concrete; concrete types are never changed. Sound: a var only gets
# a concrete type when its RHS provably has it.
fn tc_refine(pairs, i, acc, base, fnrets) {
  if i >= len(pairs) {
    return acc
  } else {
    let en = pairs[i]
    if en.ty == "any" {
      return tc_refine(pairs, i + 1, append(acc, { nm : en.nm, ty : tc_etype(en.rhs, base, fnrets), rhs : en.rhs }), base, fnrets)
    } else {
      return tc_refine(pairs, i + 1, append(acc, en), base, fnrets)
    }
  }
}

# A var's type = the single type all its bindings agree on, else "any".
fn tc_vtype(nm, pairs, i, sofar) {
  if i >= len(pairs) {
    if sofar == "" { return "any" } else { return sofar }
  } else {
    if pairs[i].nm == nm {
      if sofar == "" { return tc_vtype(nm, pairs, i + 1, pairs[i].ty) } else {
        if sofar == pairs[i].ty { return tc_vtype(nm, pairs, i + 1, sofar) } else { return tc_vtype(nm, pairs, i + 1, "any") }
      }
    } else {
      return tc_vtype(nm, pairs, i + 1, sofar)
    }
  }
}

# --- user-fn return types: a fn's type = the one concrete type ALL its returns agree
# on (else "any"). Computed with an EMPTY fnret context so nested user calls stay "any"
# (no recursion / no fixpoint). So `fn g() { return [1] }` types `let r = g()` as a list.
fn tc_fnret_lookup(nm, fnrets, i) {
  if i >= len(fnrets) { return "any" } else { if fnrets[i].nm == nm { return fnrets[i].ty } else { return tc_fnret_lookup(nm, fnrets, i + 1) } }
}
fn tc_agree(types, i, sofar) {
  if i >= len(types) {
    if sofar == "" { return "any" } else { return sofar }
  } else {
    if types[i] == "any" { return "any" } else {
      if sofar == "" { return tc_agree(types, i + 1, types[i]) } else {
        if sofar == types[i] { return tc_agree(types, i + 1, sofar) } else { return "any" }
      }
    }
  }
}
fn tc_rets_arms(arms, i, acc, pairs) {
  if i >= len(arms) { return acc } else { return tc_rets_arms(arms, i + 1, tc_rets(arms[i].body, 0, acc, pairs), pairs) }
}
fn tc_rets(body, i, acc, pairs) {
  if i >= len(body) {
    return acc
  } else {
    match body[i] {
      Ret(e) => { return tc_rets(body, i + 1, append(acc, tc_etype(e, pairs, [])), pairs) }
      If(c, tb, eb) => { return tc_rets(body, i + 1, tc_rets(eb, 0, tc_rets(tb, 0, acc, pairs), pairs), pairs) }
      While(c, wb) => { return tc_rets(body, i + 1, tc_rets(wb, 0, acc, pairs), pairs) }
      Quar(bd) => { return tc_rets(body, i + 1, tc_rets(bd, 0, acc, pairs), pairs) }
      Priv(bd) => { return tc_rets(body, i + 1, tc_rets(bd, 0, acc, pairs), pairs) }
      Commit(bd) => { return tc_rets(body, i + 1, tc_rets(bd, 0, acc, pairs), pairs) }
      Using(caps, bd) => { return tc_rets(body, i + 1, tc_rets(bd, 0, acc, pairs), pairs) }
      Match(scrut, arms) => { return tc_rets(body, i + 1, tc_rets_arms(arms, 0, acc, pairs), pairs) }
      _ => { return tc_rets(body, i + 1, acc, pairs) }
    }
  }
}
fn tc_fnret(fbody) {
  let p = tc_collect(fbody, 0, [])
  return tc_agree(tc_rets(fbody, 0, [], p), 0, "")
}
fn tc_fnrets(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(fname, ps, fbody) => { return tc_fnrets(ss, i + 1, append(acc, { nm : fname, ty : tc_fnret(fbody) })) }
      _ => { return tc_fnrets(ss, i + 1, acc) }
    }
  }
}

fn tc_etype(e, pairs, fnrets) {
  match e {
    IntLit(v) => { return "int" }
    DecLit(v) => { return "dec" }
    StrLit(sv) => { return "str" }
    BoolLit(bv) => { return "bool" }
    VarRef(nm) => { return tc_vtype(nm, pairs, 0, "") }
    Call(nm, ar) => { let bt = tc_btype(nm) if bt != "any" { return bt } else { return tc_fnret_lookup(nm, fnrets, 0) } }
    RecLit(rfn, fvals) => { return tc_recstr_e(rfn, fvals, 0, "rec:|", pairs, fnrets) }
    ListLit(elems) => { return tc_listty(elems) }
    MapLit(kx, vx) => { return "map" }
    IndexAcc(cont, idx) => { return tc_list_elem(tc_etype(cont, pairs, fnrets)) }
    FieldAcc(rec, fname) => { return tc_rec_ftype(tc_etype(rec, pairs, fnrets), fname) }
    Bin(op, l, r) => {
      if op == "+" {
        if tc_etype(l, pairs, fnrets) == "int" and tc_etype(r, pairs, fnrets) == "int" { return "int" } else { if tc_etype(l, pairs, fnrets) == "dec" and tc_etype(r, pairs, fnrets) == "dec" { return "dec" } else { return "any" } }
      } else {
        if op == "/" { return "dec" } else { if (op == "-" or op == "*") and tc_etype(l, pairs, fnrets) == "dec" and tc_etype(r, pairs, fnrets) == "dec" { return "dec" } else { if op == "-" or op == "*" { return "int" } else { return "bool" } } }
      }
    }
    _ => { return "any" }
  }
}

# Prefix a type-error message with its source line, when known (ln==0 => no location).
fn tc_at(ln, msg) {
  if msg == "" { return "" } else {
    if ln == 0 { return msg } else { return "line " + int_to_str(ln) + ": " + msg }
  }
}
fn tc_bin(op, l, r, pairs, fnrets) {
  let tl = tc_etype(l, pairs, fnrets)
  let tr = tc_etype(r, pairs, fnrets)
  if op == "/" {
    if tl != "dec" and tl != "any" { return "type error: division '/' needs decimals, got " + tc_disp(tl) } else {
      if tr != "dec" and tr != "any" { return "type error: division '/' needs decimals, got " + tc_disp(tr) } else { return "" }
    }
  } else {
  if op == "-" or op == "*" {
    if tl != "int" and tl != "dec" and tl != "any" { return "type error: arithmetic '" + op + "' needs numbers, got " + tc_disp(tl) } else {
      if tr != "int" and tr != "dec" and tr != "any" { return "type error: arithmetic '" + op + "' needs numbers, got " + tc_disp(tr) } else {
        if tl != "any" and tr != "any" and tl != tr { return "type error: arithmetic '" + op + "' mixes " + tc_disp(tl) + " and " + tc_disp(tr) } else { return "" }
      }
    }
  } else {
    if op == ">" or op == "<" or op == ">=" or op == "<=" {
      if (tl == "int" or tl == "str" or tl == "bool" or tl == "dec") and (tr == "int" or tr == "str" or tr == "bool" or tr == "dec") and tl != tr { return "type error: comparing " + tc_disp(tl) + " with " + tc_disp(tr) } else { return "" }
    } else {
      return ""
    }
  }
  }
}

fn tc_exprs(ar, i, pairs, fnrets) {
  if i >= len(ar) {
    return ""
  } else {
    let x = tc_expr(ar[i], pairs, fnrets)
    if x != "" { return x } else { return tc_exprs(ar, i + 1, pairs, fnrets) }
  }
}

fn tc_expr(e, pairs, fnrets) {
  match e {
    Bin(op, l, r, ln) => {
      let a = tc_expr(l, pairs, fnrets)
      if a != "" { return a } else {
        let b = tc_expr(r, pairs, fnrets)
        if b != "" { return b } else { return tc_at(ln, tc_bin(op, l, r, pairs, fnrets)) }
      }
    }
    Call(nm, ar, ln) => {
      let t = tc_vtype(nm, pairs, 0, "")
      if t != "any" { return tc_at(ln, "type error: calling '" + nm + "', which is " + tc_disp(t) + ", not a function") } else { return tc_exprs(ar, 0, pairs, fnrets) }
    }
    IndexAcc(cont, idx, ln) => {
      let a = tc_expr(cont, pairs, fnrets)
      if a != "" { return a } else {
        let b = tc_expr(idx, pairs, fnrets)
        if b != "" { return b } else {
          let tc = tc_etype(cont, pairs, fnrets)
          if tc == "any" or tc_islist(tc) or tc == "map" { return "" } else { return tc_at(ln, "type error: indexing " + tc_disp(tc) + " (only lists and maps are indexable)") }
        }
      }
    }
    FieldAcc(rec, fname, ln) => {
      let a = tc_expr(rec, pairs, fnrets)
      if a != "" { return a } else {
        let tr = tc_etype(rec, pairs, fnrets)
        if tr == "any" { return "" } else {
          if tc_isrec(tr) {
            if tc_rec_has(tr, fname) { return "" } else { return tc_at(ln, "type error: record has no field '" + fname + "'") }
          } else {
            return tc_at(ln, "type error: field access '." + fname + "' on " + tc_disp(tr))
          }
        }
      }
    }
    Extract(ty, e2, conf) => { return tc_expr(e2, pairs, fnrets) }
    RecLit(rfn, fvals) => { return tc_exprs(fvals, 0, pairs, fnrets) }
    ListLit(elems) => { return tc_exprs(elems, 0, pairs, fnrets) }
    MapLit(kx, vx) => {
      let a = tc_exprs(kx, 0, pairs, fnrets)
      if a != "" { return a } else { return tc_exprs(vx, 0, pairs, fnrets) }
    }
    _ => { return "" }
  }
}

fn tc_arms(arms, i, pairs, fnrets) {
  if i >= len(arms) {
    return ""
  } else {
    let x = tc_stmts(arms[i].body, 0, pairs, fnrets)
    if x != "" { return x } else { return tc_arms(arms, i + 1, pairs, fnrets) }
  }
}

fn tc_stmts(body, i, pairs, fnrets) {
  if i >= len(body) {
    return ""
  } else {
    let here = tc_stmt(body[i], pairs, fnrets)
    if here != "" { return here } else { return tc_stmts(body, i + 1, pairs, fnrets) }
  }
}

fn tc_scope(fbody, fnrets) {
  let p1 = tc_collect(fbody, 0, [])
  return tc_stmts(fbody, 0, tc_refine(p1, 0, [], p1, fnrets), fnrets)
}

fn tc_stmt(nd, pairs, fnrets) {
  match nd {
    Let(nm, e) => { return tc_expr(e, pairs, fnrets) }
    Asgn(nm, e) => { return tc_expr(e, pairs, fnrets) }
    Ret(e) => { return tc_expr(e, pairs, fnrets) }
    Call(nm, ar, ln) => {
      let t = tc_vtype(nm, pairs, 0, "")
      if t != "any" { return tc_at(ln, "type error: calling '" + nm + "', which is " + tc_disp(t) + ", not a function") } else { return tc_exprs(ar, 0, pairs, fnrets) }
    }
    If(c, tb, eb) => {
      let x = tc_expr(c, pairs, fnrets)
      if x != "" { return x } else {
        let y = tc_stmts(tb, 0, pairs, fnrets)
        if y != "" { return y } else { return tc_stmts(eb, 0, pairs, fnrets) }
      }
    }
    While(c, wb) => {
      let x = tc_expr(c, pairs, fnrets)
      if x != "" { return x } else { return tc_stmts(wb, 0, pairs, fnrets) }
    }
    Quar(bd) => { return tc_stmts(bd, 0, pairs, fnrets) }
    Priv(bd) => { return tc_stmts(bd, 0, pairs, fnrets) }
    Commit(bd) => { return tc_stmts(bd, 0, pairs, fnrets) }
    Using(caps, bd) => { return tc_stmts(bd, 0, pairs, fnrets) }
    Match(scrut, arms) => {
      let x = tc_expr(scrut, pairs, fnrets)
      if x != "" { return x } else { return tc_arms(arms, 0, pairs, fnrets) }
    }
    FnDef(fname, ps, fbody) => { return tc_scope(fbody, fnrets) }
    _ => { return "" }
  }
}

fn typecheck(tree) {
  match tree {
    Prog(ss) => {
      let fr = tc_fnrets(ss, 0, [])
      return tc_scope(ss, fr)
    }
    _ => { return "" }
  }
}

# --- match exhaustiveness: a `match` over a value whose CLOSED TYPE is known (it came
# from extract<T>) must cover every variant of T, or carry a `_` arm. A missing variant is
# a value in the type's domain that falls through to a run-time failure — reported here as
# ILL-FORMED. Sound by construction: it checks only a scrutinee that is a variable bound
# (unambiguously, in scope) by extract<T>; an unknown scrutinee or a `_` arm yields no error.
fn ex_typemap(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      TypeDecl(tname, vnames, ptypes) => { return ex_typemap(ss, i + 1, append(acc, { tn : tname, vs : vnames })) }
      _ => { return ex_typemap(ss, i + 1, acc) }
    }
  }
}
fn ex_variants(tn, tmap, i) {
  if i >= len(tmap) { return [] } else { if tmap[i].tn == tn { return tmap[i].vs } else { return ex_variants(tn, tmap, i + 1) } }
}
fn ex_extract_ty(e) {
  match e { Extract(ty, inner, conf) => { return ty } _ => { return "*" } }
}
fn ex_binds_arms(arms, i, acc) {
  if i >= len(arms) { return acc } else { return ex_binds_arms(arms, i + 1, ex_binds(arms[i].body, 0, acc)) }
}
fn ex_binds(body, i, acc) {
  if i >= len(body) {
    return acc
  } else {
    match body[i] {
      Let(nm, e) => { return ex_binds(body, i + 1, append(acc, { nm : nm, ty : ex_extract_ty(e) })) }
      Asgn(nm, e) => { return ex_binds(body, i + 1, append(acc, { nm : nm, ty : ex_extract_ty(e) })) }
      If(c, tb, eb) => { return ex_binds(body, i + 1, ex_binds(eb, 0, ex_binds(tb, 0, acc))) }
      While(c, wb) => { return ex_binds(body, i + 1, ex_binds(wb, 0, acc)) }
      Quar(bd) => { return ex_binds(body, i + 1, ex_binds(bd, 0, acc)) }
      Priv(bd) => { return ex_binds(body, i + 1, ex_binds(bd, 0, acc)) }
      Commit(bd) => { return ex_binds(body, i + 1, ex_binds(bd, 0, acc)) }
      Using(caps, bd) => { return ex_binds(body, i + 1, ex_binds(bd, 0, acc)) }
      Match(scrut, arms) => { return ex_binds(body, i + 1, ex_binds_arms(arms, 0, acc)) }
      _ => { return ex_binds(body, i + 1, acc) }
    }
  }
}
# The single extract-type all of nm's bindings agree on, else "" (unknown/ambiguous).
fn ex_vtype(nm, binds, i, sofar) {
  if i >= len(binds) {
    return sofar
  } else {
    if binds[i].nm == nm {
      if binds[i].ty == "*" { return ex_vtype(nm, binds, i + 1, "*") } else {
        if sofar == "" { return ex_vtype(nm, binds, i + 1, binds[i].ty) } else {
          if sofar == binds[i].ty { return ex_vtype(nm, binds, i + 1, sofar) } else { return ex_vtype(nm, binds, i + 1, "*") }
        }
      }
    } else {
      return ex_vtype(nm, binds, i + 1, sofar)
    }
  }
}
fn ex_has_wild(arms, i) { if i >= len(arms) { return false } else { if arms[i].pname == "_" { return true } else { return ex_has_wild(arms, i + 1) } } }
fn ex_arm_has(arms, v, i) { if i >= len(arms) { return false } else { if arms[i].pname == v { return true } else { return ex_arm_has(arms, v, i + 1) } } }
fn ex_first_missing(variants, i, arms) {
  if i >= len(variants) { return "" } else { if ex_arm_has(arms, variants[i], 0) { return ex_first_missing(variants, i + 1, arms) } else { return variants[i] } }
}
fn ex_match(scrut, arms, ln, binds, tmap) {
  match scrut {
    VarRef(v) => {
      let t = ex_vtype(v, binds, 0, "")
      if t == "" or t == "*" { return "" } else {
        let variants = ex_variants(t, tmap, 0)
        if len(variants) == 0 or ex_has_wild(arms, 0) { return "" } else {
          let miss = ex_first_missing(variants, 0, arms)
          if miss == "" { return "" } else { return "line " + int_to_str(ln) + ": non-exhaustive match on '" + t + "' — no arm for '" + miss + "' (add it, or a '_' arm)" }
        }
      }
    }
    _ => { return "" }
  }
}
fn ex_arms_walk(arms, i, binds, tmap) {
  if i >= len(arms) { return "" } else {
    let x = ex_stmts(arms[i].body, 0, binds, tmap)
    if x != "" { return x } else { return ex_arms_walk(arms, i + 1, binds, tmap) }
  }
}
fn ex_stmt(nd, binds, tmap) {
  match nd {
    Match(scrut, arms, ln) => {
      let m = ex_match(scrut, arms, ln, binds, tmap)
      if m != "" { return m } else { return ex_arms_walk(arms, 0, binds, tmap) }
    }
    If(c, tb, eb) => {
      let x = ex_stmts(tb, 0, binds, tmap)
      if x != "" { return x } else { return ex_stmts(eb, 0, binds, tmap) }
    }
    While(c, wb) => { return ex_stmts(wb, 0, binds, tmap) }
    Quar(bd) => { return ex_stmts(bd, 0, binds, tmap) }
    Priv(bd) => { return ex_stmts(bd, 0, binds, tmap) }
    Commit(bd) => { return ex_stmts(bd, 0, binds, tmap) }
    Using(caps, bd) => { return ex_stmts(bd, 0, binds, tmap) }
    FnDef(fname, ps, fbody) => { return ex_scope(fbody, tmap) }
    _ => { return "" }
  }
}
fn ex_stmts(body, i, binds, tmap) {
  if i >= len(body) {
    return ""
  } else {
    let here = ex_stmt(body[i], binds, tmap)
    if here != "" { return here } else { return ex_stmts(body, i + 1, binds, tmap) }
  }
}
fn ex_scope(fbody, tmap) {
  return ex_stmts(fbody, 0, ex_binds(fbody, 0, []), tmap)
}
fn exhaustive(tree) {
  match tree {
    Prog(ss) => { return ex_scope(ss, ex_typemap(ss, 0, [])) }
    _ => { return "" }
  }
}

# --- source front-gate: reject malformed input with a clear PARSE ERROR before it can
# reach the (recursive-descent) parser, so `check` never hangs, never crashes, and never
# prints SAFE on garbage. It scans the raw source exactly as the lexer does — skipping
# `#` comments and `"` string bodies — then verifies brackets balance, strings close, and
# every code character is legal Ondos punctuation. Comment/string prose (em-dashes, `@`,
# backticks, ...) is skipped, so this is false-positive-free on real programs.
fn pg_punct(c) {
  return c == "(" or c == ")" or c == "{" or c == "}" or c == "[" or c == "]"
      or c == "," or c == ":" or c == "." or c == "|" or c == "=" or c == "<"
      or c == ">" or c == "+" or c == "-" or c == "*" or c == "/" or c == "!"
}
# skip a string body from i (just past the opening quote); returns the index past the
# closing quote, or -1 if the source ends first (unterminated).
fn pg_str(s, i) {
  if i >= len(s) { return 0 - 1 } else {
    let c = char_at(s, i)
    if c == "\"" { return i + 1 } else { if c == "\\" { return pg_str(s, i + 2) } else { return pg_str(s, i + 1) } }
  }
}
fn pg_count_nl(s, i, e, n) {
  if i >= e { return n } else { if char_at(s, i) == "\n" { return pg_count_nl(s, i + 1, e, n + 1) } else { return pg_count_nl(s, i + 1, e, n) } }
}
fn pg_at(ln, msg) { return "line " + int_to_str(ln) + ": " + msg }
fn pg_scan(s, i, cb, cp, cs, ln) {
  if i >= len(s) {
    if cb > 0 { return "unclosed '{'" } else { if cp > 0 { return "unclosed '('" } else { if cs > 0 { return "unclosed '['" } else { return "" } } }
  } else {
    let c = char_at(s, i)
    if c == "\n" { return pg_scan(s, i + 1, cb, cp, cs, ln + 1) } else {
    if c == "#" { return pg_scan(s, scan_while(s, i, is_not_newline), cb, cp, cs, ln) } else {
    if c == "\"" { let e = pg_str(s, i + 1)  if e < 0 { return pg_at(ln, "unterminated string literal") } else { return pg_scan(s, e, cb, cp, cs, pg_count_nl(s, i, e, ln)) } } else {
    if is_alnum(c) or is_space(c) { return pg_scan(s, i + 1, cb, cp, cs, ln) } else {
    if c == "{" { return pg_scan(s, i + 1, cb + 1, cp, cs, ln) } else {
    if c == "}" { if cb == 0 { return pg_at(ln, "unmatched '}'") } else { return pg_scan(s, i + 1, cb - 1, cp, cs, ln) } } else {
    if c == "(" { return pg_scan(s, i + 1, cb, cp + 1, cs, ln) } else {
    if c == ")" { if cp == 0 { return pg_at(ln, "unmatched ')'") } else { return pg_scan(s, i + 1, cb, cp - 1, cs, ln) } } else {
    if c == "[" { return pg_scan(s, i + 1, cb, cp, cs + 1, ln) } else {
    if c == "]" { if cs == 0 { return pg_at(ln, "unmatched ']'") } else { return pg_scan(s, i + 1, cb, cp, cs - 1, ln) } } else {
    if pg_punct(c) { return pg_scan(s, i + 1, cb, cp, cs, ln) } else {
      return pg_at(ln, "unexpected character '" + c + "'")
    } } } } } } } } } } }
  }
}
fn parse_gate(s) { return pg_scan(s, 0, 0, 0, 0, 1) }

# --- locate a diagnostic in the source. For the undefined-name / undefined-function
# cases the name appears ONLY at the use site (it is undefined, so never declared), so
# the first occurrence of that identifier token is the exact error line. Other diagnostics
# (arity, type, exhaustiveness) reference names that also appear at their definitions, so
# locating them would mislead — those keep their (line-less) message. Source-scanning here
# skips comments and strings exactly as the lexer does, so it never matches inside prose.
fn wf_line(src, nm, i, ln) {
  if i >= len(src) {
    return 0
  } else {
    let c = char_at(src, i)
    if c == "\n" { return wf_line(src, nm, i + 1, ln + 1) } else {
    if c == "#" { return wf_line(src, nm, scan_while(src, i, is_not_newline), ln) } else {
    if c == "\"" { let e = pg_str(src, i + 1)  if e < 0 { return 0 } else { return wf_line(src, nm, e, pg_count_nl(src, i, e, ln)) } } else {
    if is_alpha(c) { let e = scan_while(src, i, is_alnum)  if substring(src, i, e) == nm { return ln } else { return wf_line(src, nm, e, ln) } } else {
    if is_digit(c) { return wf_line(src, nm, scan_while(src, i, is_digit), ln) } else {
      return wf_line(src, nm, i + 1, ln)
    } } } } }
  }
}
# extract the name from a "<prefix>'<name>'..." diagnostic (prefix ends with the open quote).
fn wf_qname(msg, prefix) {
  let rest = substring(msg, len(prefix), len(msg))
  return substring(rest, 0, index_of(rest, "'"))
}
fn wf_with_line(src, nm, msg) {
  let ln = wf_line(src, nm, 0, 1)
  if ln == 0 { return msg } else { return "line " + int_to_str(ln) + ": " + msg }
}
fn wf_locate(src, msg) {
  if starts_with(msg, "undefined name '") { return wf_with_line(src, wf_qname(msg, "undefined name '"), msg) } else {
    if starts_with(msg, "call to undefined function '") { return wf_with_line(src, wf_qname(msg, "call to undefined function '"), msg) } else { return msg }
  }
}

let src = loadSource("input.os")
let pe = parse_gate(src)
privileged {
  if pe != "" {
    emit("PARSE ERROR: " + pe)
  } else {
    let tree = Prog(resolve_all(src))
    let wf = wellformed(tree)
    if wf != "" {
      emit("ILL-FORMED: " + wf_locate(src, wf))
    } else {
      let ty = typecheck(tree)
      if ty != "" {
        emit("ILL-FORMED: " + wf_locate(src, ty))
      } else {
        let ex = exhaustive(tree)
        if ex != "" {
          emit("ILL-FORMED: " + wf_locate(src, ex))
        } else {
          let result = check_program(tree)
          let cbad = cost_check(tree)
          let confbad = conf_check(tree)
          match result {
            St(t, c, f, r, b, bl) => {
              if b == 0 and cbad == 0 and confbad == 0 { emit("SAFE") } else {
                if b > 0 and bl != 0 { emit("UNSAFE: line " + int_to_str(bl) + ": tainted data reaches a sink or drives control flow — route it through extract<ClosedType> in a quarantined block first") } else { emit("UNSAFE") }
              }
            }
          }
        }
      }
    }
  }
}
