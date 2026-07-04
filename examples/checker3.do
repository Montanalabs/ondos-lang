#! The injection-safety checker. Enforces trust (taint), cost, reversibility,
#! confidence, the effect-kind `allow` policy, and capability attenuation, then
#! emits SAFE or UNSAFE. This is the authoritative gate `native-codegen/check` runs.
#! @requires loadSource — reads the program under check
#! @effect io — emits the verdict

# checker3.do — a CONTEXT-AWARE TRUST CHECKER for Eidos, written in Eidos.
# The faithful successor to checker2.do: it tracks which variables are tainted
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
import eidos_ast

grant loadSource trusted
grant emit

type St = St(tnt, tntc, ft, rt, bad)
# Confidence-pass state: parallel var-name / floor lists + violation count.
type Cst = Cst(cn, cv, bad)

# A capability is a SINK (effect) iff its grant modifiers do NOT mark it as a
# `trusted` read or an `input` capability (those are data SOURCES, not sinks).
fn is_effect_mods(mods) {
  return includes(mods, "trusted") == false and includes(mods, "input") == false
}
fn add_sinks(names, mods, j, acc) {
  if j >= len(names) { return acc }
  else {
    if is_effect_mods(mods[j]) { return add_sinks(names, mods, j + 1, append(acc, names[j])) }
    else { return add_sinks(names, mods, j + 1, acc) }
  }
}
# Collect the program's granted sink names from its top-level `grant`s — the
# real sink set (replaces the old hard-coded is_sink name heuristic).
fn collect_sinks(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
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
  if j >= len(names) { return acc }
  else {
    if includes(mods[j], "input") { return add_inputs(names, mods, j + 1, append(acc, names[j])) }
    else { return add_inputs(names, mods, j + 1, acc) }
  }
}
fn collect_inputs(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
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
  if j >= len(names) { return acc }
  else {
    if includes(mods[j], "irreversible") { return add_irrev(names, mods, j + 1, append(acc, names[j])) }
    else { return add_irrev(names, mods, j + 1, acc) }
  }
}
fn collect_irrev(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      Grant(names, mods) => { return collect_irrev(ss, i + 1, add_irrev(names, mods, 0, acc)) }
      _ => { return collect_irrev(ss, i + 1, acc) }
    }
  }
}

# --- effect KINDS + allow policy ----------------------------------------
# The kind of an effect from its `:kind` modifier (default "effect").
fn mods_kind(mods, i) {
  if i >= len(mods) { return "effect" }
  else {
    if mods[i] == ":kind" { return mods[i + 1] }
    else { return mods_kind(mods, i + 1) }
  }
}
fn add_kinds(names, mods, j, acc) {
  if j >= len(names) { return acc }
  else {
    if is_effect_mods(mods[j]) { return add_kinds(names, mods, j + 1, append(acc, mods_kind(mods[j], 0))) }
    else { return add_kinds(names, mods, j + 1, acc) }
  }
}
# Effect kinds, parallel to collect_sinks' names (same effect-filtering order).
fn collect_kinds(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      Grant(names, mods) => { return collect_kinds(ss, i + 1, add_kinds(names, mods, 0, acc)) }
      _ => { return collect_kinds(ss, i + 1, acc) }
    }
  }
}
fn find_allow(ss, i) {
  if i >= len(ss) { return [] }
  else {
    match ss[i] {
      Allow(kinds) => { return kinds }
      _ => { return find_allow(ss, i + 1) }
    }
  }
}
fn has_allow(ss, i) {
  if i >= len(ss) { return false }
  else {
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
    } else { return 0 }
  } else { return 0 }
}

# --- capability attenuation (using) -------------------------------------
# Intersection: the elements of `a` also present in `b` (authority narrows).
fn intersect(a, b, i, acc) {
  if i >= len(a) { return acc }
  else {
    if includes(b, a[i]) { return intersect(a, b, i + 1, append(acc, a[i])) }
    else { return intersect(a, b, i + 1, acc) }
  }
}
# A `using` may only name GRANTED capabilities (else it's a violation).
fn caps_bad(caps, i, env) {
  if i >= len(caps) { return 0 }
  else { return b2i(includes(env.sinks, caps[i]) == false) + caps_bad(caps, i + 1, env) }
}

fn b2i(x) { if x { return 1 } else { return 0 } }

# Drop every occurrence of `nm` from `xs`.
fn without(xs, nm, i, acc) {
  if i >= len(xs) { return acc }
  else {
    if xs[i] == nm { return without(xs, nm, i + 1, acc) }
    else { return without(xs, nm, i + 1, append(acc, xs[i])) }
  }
}

# Drop every entry of `xs` that starts with `prefix` (clears a record's old
# "var#field" keys when the variable is re-bound).
fn without_prefix(xs, prefix, i, acc) {
  if i >= len(xs) { return acc }
  else {
    if starts_with(xs[i], prefix) { return without_prefix(xs, prefix, i + 1, acc) }
    else { return without_prefix(xs, prefix, i + 1, append(acc, xs[i])) }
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
    Extract(ty, inner, conf) => { return false }         # extract is the trust bridge
    VarRef(nm) => { return includes(tnt, nm) }
    IntLit(v) => { return false }
    Call(nm, ar) => {
      # An input-capability call is itself a taint source; a fn that ALWAYS returns
      # tainted data (internal source reaches a return, no tainted param needed) is
      # tainted regardless of args; otherwise fall to interprocedural param-flow.
      if includes(smap.inputs, nm) { return true }
      else { if includes(smap.aret, nm) { return true }
      else { if includes(smap.names, nm) { return call_flows_tainted(ar, nm, 0, tnt, ft, rt, smap) }
      else { return taint_any(ar, tnt, ft, rt, smap, 0) } } }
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
      if rn != "" and includes(rt, rn) { return includes(ft, rn + "#" + fname) }
      else { return taint_of(rec, tnt, ft, rt, smap) }
    }
    ListLit(elems) => { return taint_any(elems, tnt, ft, rt, smap, 0) }
    MapLit(kexprs, vexprs) => { return taint_any(kexprs, tnt, ft, rt, smap, 0) or taint_any(vexprs, tnt, ft, rt, smap, 0) }
    IndexAcc(cont, idx) => { return taint_of(cont, tnt, ft, rt, smap) or taint_of(idx, tnt, ft, rt, smap) }
    TypeDecl(tname, vnames, arities) => { return false }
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
  if i >= len(ar) { return false }
  else {
    if taint_of(ar[i], tnt, ft, rt, smap) { return true }
    else { return taint_any(ar, tnt, ft, rt, smap, i + 1) }
  }
}

# A call is tainted iff some arg at a FLOWING param position is tainted. Flowing
# positions are looked up in the FLAT `smap.flowset` ("fnname#position" keys) —
# a flat list<str> membership, avoiding nested lists (the depth-3 shape clamp).
fn call_flows_tainted(ar, nm, i, tnt, ft, rt, smap) {
  if i >= len(ar) { return false }
  else {
    if includes(smap.flowset, nm + "#" + i) and taint_of(ar[i], tnt, ft, rt, smap) { return true }
    else { return call_flows_tainted(ar, nm, i + 1, tnt, ft, rt, smap) }
  }
}

# --- interprocedural flow summaries -------------------------------------
# A fn body is "straight-line" (only let/asgn/return) iff we compute EXACT
# per-param flow; a body with control flow / blocks stays CONSERVATIVE (all
# params flow) — sound (never under-taints), preserving every real taint path.
fn is_straight(body, i) {
  if i >= len(body) { return true }
  else {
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
  if i >= len(body) { return false }
  else {
    match body[i] {
      Ret(e) => { return taint_of(e, tnt, [], [], es) or straight_ret(body, i + 1, tnt, es) }
      Let(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return straight_ret(body, i + 1, append(cl, nm), es) }
        else { return straight_ret(body, i + 1, cl, es) }
      }
      Asgn(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return straight_ret(body, i + 1, append(cl, nm), es) }
        else { return straight_ret(body, i + 1, cl, es) }
      }
      _ => { return straight_ret(body, i + 1, tnt, es) }
    }
  }
}
# The params whose taint flows to the return (probe each param alone).
fn flow_params(params, body, j, acc, es) {
  if j >= len(params) { return acc }
  else {
    if straight_ret(body, 0, [params[j]], es) { return flow_params(params, body, j + 1, append(acc, params[j]), es) }
    else { return flow_params(params, body, j + 1, acc, es) }
  }
}
# Add "fn#position" keys for the flowing param positions of one function.
fn add_flowset(fn2, params, flows, p, acc) {
  if p >= len(params) { return acc }
  else {
    if includes(flows, params[p]) { return add_flowset(fn2, params, flows, p + 1, append(acc, fn2 + "#" + p)) }
    else { return add_flowset(fn2, params, flows, p + 1, acc) }
  }
}
# Build the flat flowset by walking the top-level statements: for each FnDef,
# use the `body`/`ps` bound by the match (their ADT field types are preserved —
# collecting bodies into a list-of-lists and indexing it hits the depth-3 shape
# clamp). Straight-line bodies -> exact flowing positions; control-flow -> all.
fn build_flowset(ss, i, acc, es) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if is_straight(body, 0) {
          return build_flowset(ss, i + 1, add_flowset(fname, ps, flow_params(ps, body, 0, [], es), 0, acc), es)
        } else {
          return build_flowset(ss, i + 1, add_flowset(fname, ps, ps, 0, acc), es)
        }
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
  if p >= len(ar) { return false }
  else {
    if includes(pl, nm + "#" + p) and taint_of(ar[p], tnt, [], [], es) { return true }
    else { return pos_leaks(nm, ar, p + 1, tnt, pl, es) }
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
  if p >= len(ar) { return false }
  else { return expr_leaks(ar[p], tnt, sinks, pl, es) or args_leak(ar, p + 1, tnt, sinks, pl, es) }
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
  if i >= len(arms) { return false }
  else { return leak_body(arms[i].body, 0, tnt, sinks, pl, es) or arms_leak(arms, i + 1, tnt, sinks, pl, es) }
}
fn leak_body(body, i, tnt, sinks, pl, es) {
  if i >= len(body) { return false }
  else {
    match body[i] {
      Let(nm, e) => { if expr_leaks(e, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, leak_bind(nm, e, tnt, es), sinks, pl, es) } }
      Asgn(nm, e) => { if expr_leaks(e, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, leak_bind(nm, e, tnt, es), sinks, pl, es) } }
      Call(nm, ar) => { if call_leaks(nm, ar, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      Ret(e) => { if expr_leaks(e, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      If(c, tb, eb) => { if leak_body(tb, 0, tnt, sinks, pl, es) or leak_body(eb, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      While(c, wb) => { if leak_body(wb, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      Quar(bd) => { if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      Priv(bd) => { if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      Commit(bd) => { if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      Using(caps, bd) => { if leak_body(bd, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      Match(scrut, arms) => { if arms_leak(arms, 0, tnt, sinks, pl, es) { return true } else { return leak_body(body, i + 1, tnt, sinks, pl, es) } }
      _ => { return leak_body(body, i + 1, tnt, sinks, pl, es) }
    }
  }
}
fn leak_params(fname, ps, body, j, acc, sinks, pl, es) {
  if j >= len(ps) { return acc }
  else {
    if leak_body(body, 0, [ps[j]], sinks, pl, es) { return leak_params(fname, ps, body, j + 1, append(acc, fname + "#" + j), sinks, pl, es) }
    else { return leak_params(fname, ps, body, j + 1, acc, sinks, pl, es) }
  }
}
fn build_leakset(ss, i, acc, sinks, pl, es) {
  if i >= len(ss) { return acc }
  else {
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
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if leak_body(body, 0, [], sinks, pl, es) { return build_aleak(ss, i + 1, append(acc, fname), sinks, pl, es) }
        else { return build_aleak(ss, i + 1, acc, sinks, pl, es) }
      }
      _ => { return build_aleak(ss, i + 1, acc, sinks, pl, es) }
    }
  }
}

# The check at a call site: a tainted arg passed at a LEAKING position of a
# called fn means that tainted data reaches a sink inside the body -> violation.
fn leak_pos_bad(nm, ar, p, tnt, ft, rt, smap) {
  if p >= len(ar) { return 0 }
  else {
    if includes(smap.leakset, nm + "#" + p) and taint_of(ar[p], tnt, ft, rt, smap) {
      return 1 + leak_pos_bad(nm, ar, p + 1, tnt, ft, rt, smap)
    } else { return leak_pos_bad(nm, ar, p + 1, tnt, ft, rt, smap) }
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
      let base = leak_pos_bad(nm, ar, 0, tnt, ft, rt, env.smap) + b2i(includes(env.smap.aleak, nm)) + leak_bad_list(ar, 0, tnt, ft, rt, ctx, env, att, avail, seen)
      if includes(env.smap.names, nm) { return base + fnbody_bad(nm, ar, tnt, ft, rt, ctx, env, att, avail, seen) }
      else { return base }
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
  if i >= len(xs) { return 0 }
  else { return leak_bad(xs[i], tnt, ft, rt, ctx, env, att, avail, seen) + leak_bad_list(xs, i + 1, tnt, ft, rt, ctx, env, att, avail, seen) }
}

# --- ALWAYS-RETURNS-TAINTED (aret) ------------------------------------------
# A fn is in `aret` when its return can carry taint that arises INSIDE the body
# (a `fetch` or input-capability read) with NO tainted parameter — so calling it
# yields tainted data unconditionally (e.g. `fn f() { return fetch<web> }`). This
# is the return-side dual of `aleak` (which is about internal taint reaching a
# SINK). Without it, `let r = f()` would leave `r` untrusted -> a laundering hole.
fn arms_ret_tainted(arms, i, tnt, es) {
  if i >= len(arms) { return false }
  else { return body_ret_tainted(arms[i].body, 0, tnt, es) or arms_ret_tainted(arms, i + 1, tnt, es) }
}
fn body_ret_tainted(body, i, tnt, es) {
  if i >= len(body) { return false }
  else {
    match body[i] {
      Ret(e) => { if taint_of(e, tnt, [], [], es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      Let(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return body_ret_tainted(body, i + 1, append(cl, nm), es) }
        else { return body_ret_tainted(body, i + 1, cl, es) }
      }
      Asgn(nm, e) => {
        let cl = without(tnt, nm, 0, [])
        if taint_of(e, tnt, [], [], es) { return body_ret_tainted(body, i + 1, append(cl, nm), es) }
        else { return body_ret_tainted(body, i + 1, cl, es) }
      }
      If(c, tb, eb) => { if body_ret_tainted(tb, 0, tnt, es) or body_ret_tainted(eb, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      While(c, wb) => { if body_ret_tainted(wb, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      Match(scrut, arms) => { if arms_ret_tainted(arms, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      Quar(bd) => { if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      Priv(bd) => { if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      Commit(bd) => { if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      Using(caps, bd) => { if body_ret_tainted(bd, 0, tnt, es) { return true } else { return body_ret_tainted(body, i + 1, tnt, es) } }
      _ => { return body_ret_tainted(body, i + 1, tnt, es) }
    }
  }
}
fn build_aret(ss, i, acc, es) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        if body_ret_tainted(body, 0, [], es) { return build_aret(ss, i + 1, append(acc, fname), es) }
        else { return build_aret(ss, i + 1, acc, es) }
      }
      _ => { return build_aret(ss, i + 1, acc, es) }
    }
  }
}
# Fixpoint: a fn returning the result of ANOTHER aret fn (`fn f(){return g()}`)
# only becomes visible once g is known, so iterate until the set stops growing.
fn build_aret_fix(ss, prev, inputs) {
  let es = {names: [], flowset: [], inputs: inputs, aret: prev}
  let next = build_aret(ss, 0, [], es)
  if len(next) == len(prev) { return next } else { return build_aret_fix(ss, next, inputs) }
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
  let inputs = collect_inputs(ss, 0, [])
  let aret = build_aret_fix(ss, [], inputs)
  let es = {names: [], flowset: [], inputs: inputs, aret: aret}
  let sinks = collect_sinks(ss, 0, [])
  let pl = build_leakset_fix(ss, [], sinks, es)
  return {names: collect_fnames(ss, 0, []), flowset: build_flowset(ss, 0, [], es), leakset: pl, aleak: build_aleak(ss, 0, [], sinks, pl, es), inputs: inputs, aret: aret}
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
    TypeDecl(tname, vnames, arities) => { return false }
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
  if i >= len(fnames) { return acc }
  else {
    if taint_of(fvals[i], tnt, ft, rt, smap) {
      return add_fields(nm, fnames, fvals, i + 1, append(acc, nm + "#" + fnames[i]), tnt, ft, rt, smap)
    } else {
      return add_fields(nm, fnames, fvals, i + 1, acc, tnt, ft, rt, smap)
    }
  }
}

# Copy field-taint entries from a source record's "oldp<field>" keys to "newp<field>"
# (so an aliased record keeps per-field precision).
fn copy_fields(ft, oldp, newp, i, acc) {
  if i >= len(ft) { return acc }
  else {
    if starts_with(ft[i], oldp) {
      let suffix = substring(ft[i], len(oldp), len(ft[i]))
      return copy_fields(ft, oldp, newp, i + 1, append(acc, newp + suffix))
    } else { return copy_fields(ft, oldp, newp, i + 1, acc) }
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
      if taint_any(fvals, tnt, ft, rt, smap, 0) {
        return St(append(cleared, nm), append(clearedc, nm), ft2, append(rt1, nm), 0)
      } else {
        return St(cleared, clearedc, ft2, append(rt1, nm), 0)
      }
    }
    VarRef(m) => {
      if includes(rt, m) {
        # alias of a tracked record: copy its per-field taint so nm.field stays precise
        let ft2 = copy_fields(ft, m + "#", nm + "#", 0, ft1)
        if includes(tnt, m) {
          return St(append(cleared, nm), append(clearedc, nm), ft2, append(rt1, nm), 0)
        } else { return St(cleared, clearedc, ft2, append(rt1, nm), 0) }
      } else {
        if includes(tnt, m) {
          if includes(tntc, m) { return St(append(cleared, nm), append(clearedc, nm), ft1, rt1, 0) }
          else { return St(append(cleared, nm), clearedc, ft1, rt1, 0) }
        } else { return St(cleared, clearedc, ft1, rt1, 0) }
      }
    }
    _ => {
      if taint_of(e, tnt, ft, rt, smap) {
        if is_container_expr(e, tntc) {
          return St(append(cleared, nm), append(clearedc, nm), ft1, rt1, 0)   # tainted container
        } else {
          return St(append(cleared, nm), clearedc, ft1, rt1, 0)               # tainted scalar
        }
      } else {
        return St(cleared, clearedc, ft1, rt1, 0)                             # trusted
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
      if is_priv_class(ctx) and includes(tnt, nm) and includes(tntc, nm) == false { return 1 }
      else { return 0 }
    }
    Bin(op, l, r) => { return expr_bad(l, tnt, tntc, ctx) + expr_bad(r, tnt, tntc, ctx) }
    Call(nm, ar) => { return expr_bad_list(ar, 0, tnt, tntc, ctx) }
    RecLit(fnames, fvals) => { return expr_bad_list(fvals, 0, tnt, tntc, ctx) }
    ListLit(elems) => { return expr_bad_list(elems, 0, tnt, tntc, ctx) }
    MapLit(kexprs, vexprs) => { return expr_bad_list(kexprs, 0, tnt, tntc, ctx) + expr_bad_list(vexprs, 0, tnt, tntc, ctx) }
    IndexAcc(cont, idx) => { return expr_bad(cont, tnt, tntc, ctx) + expr_bad(idx, tnt, tntc, ctx) }
    FieldAcc(rec, fname) => { return expr_bad(rec, tnt, tntc, ctx) }
    IntLit(v) => { return 0 }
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
    TypeDecl(tname, vnames, arities) => { return 0 }
    Match(scrut, arms) => { return 0 }
    Import(mname) => { return 0 }
    Grant(names, mods) => { return 0 }
    Budget(n) => { return 0 }
    Allow(kinds) => { return 0 }
  }
}

fn expr_bad_list(xs, i, tnt, tntc, ctx) {
  if i >= len(xs) { return 0 }
  else { return expr_bad(xs[i], tnt, tntc, ctx) + expr_bad_list(xs, i + 1, tnt, tntc, ctx) }
}

# --- statement walk, threading taint state + context --------------------
# `att` = whether authority has been attenuated by an enclosing `using` (0/1);
# `avail` = the currently-available capability set (meaningful only when att=1).
fn check_stmts(ss, i, st, ctx, env, att, avail, seen) {
  if i >= len(ss) { return st }
  else {
    match check_stmt(ss[i], st, ctx, env, att, avail, seen) {
      St(t, c, f, r, b) => { return check_stmts(ss, i + 1, St(t, c, f, r, b), ctx, env, att, avail, seen) }
    }
  }
}

# Walk each match arm's body, threading state (arms are alternatives, so a
# violation in ANY arm counts; taint threads sequentially — a sound over-approx).
fn check_arms(arms, i, st, ctx, env, att, avail, seen) {
  if i >= len(arms) { return st }
  else {
    match check_stmts(arms[i].body, 0, st, ctx, env, att, avail, seen) {
      St(t, c, f, r, b) => { return check_arms(arms, i + 1, St(t, c, f, r, b), ctx, env, att, avail, seen) }
    }
  }
}

# --- context-sensitive fn-body checking ---------------------------------
fn find_fn_params(ss, nm, i) {
  if i >= len(ss) { return [] }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { if fname == nm { return ps } else { return find_fn_params(ss, nm, i + 1) } }
      _ => { return find_fn_params(ss, nm, i + 1) }
    }
  }
}
fn find_fn_body(ss, nm, i) {
  if i >= len(ss) { return [] }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { if fname == nm { return body } else { return find_fn_body(ss, nm, i + 1) } }
      _ => { return find_fn_body(ss, nm, i + 1) }
    }
  }
}
# The params tainted at this call site (param i tainted iff arg i is tainted).
fn bind_params(ps, ar, i, acc, tnt, ft, rt, smap) {
  if i >= len(ps) { return acc }
  else {
    if i < len(ar) {
      if taint_of(ar[i], tnt, ft, rt, smap) { return bind_params(ps, ar, i + 1, append(acc, ps[i]), tnt, ft, rt, smap) }
      else { return bind_params(ps, ar, i + 1, acc, tnt, ft, rt, smap) }
    } else { return bind_params(ps, ar, i + 1, acc, tnt, ft, rt, smap) }
  }
}
# Check a called fn's BODY in the CALLER's context, params bound to arg-taints,
# recursion-guarded by `seen`. Reuses check_stmts, so it catches everything the
# top-level check does INSIDE the body: sink placement, fetch/extract placement,
# irreversible-in-commit, branch/loop-on-tainted, attenuation — the discipline /
# implicit-flow rules the injection-only leakset does not cover.
fn fnbody_bad(nm, ar, tnt, ft, rt, ctx, env, att, avail, seen) {
  if includes(seen, nm) { return 0 }
  else {
    let bd = find_fn_body(env.ss, nm, 0)
    let btnt = bind_params(find_fn_params(env.ss, nm, 0), ar, 0, [], tnt, ft, rt, env.smap)
    match check_stmts(bd, 0, St(btnt, [], [], [], 0), ctx, env, att, avail, append(seen, nm)) {
      St(t, c, f, r, b) => { return b }
    }
  }
}

fn check_stmt(nd, st, ctx, env, att, avail, seen) {
  match st {
    St(tnt, tntc, ft, rt, bad) => {
      match nd {
        Let(nm, e) => {
          let b2 = bad + expr_bad(e, tnt, tntc, ctx) + leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen)
          match bind(nm, e, tnt, tntc, ft, rt, env.smap) {
            St(t2, c2, f2, r2, z) => { return St(t2, c2, f2, r2, b2) }
          }
        }
        Asgn(nm, e) => {
          let b2 = bad + expr_bad(e, tnt, tntc, ctx) + leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen)
          match bind(nm, e, tnt, tntc, ft, rt, env.smap) {
            St(t2, c2, f2, r2, z) => { return St(t2, c2, f2, r2, b2) }
          }
        }
        Quar(bd) => { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, bad), "quar", env, att, avail, seen) }
        Priv(bd) => {
          let opened = bad + b2i(ctx == "quar")     # privileged inside quarantined
          return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened), "priv", env, att, avail, seen)
        }
        Commit(bd) => {
          let opened = bad + b2i(ctx == "quar")     # commit inside quarantined
          return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened), "commit", env, att, avail, seen)
        }
        Using(caps, bd) => {
          # attenuate authority: narrow the available set (intersect if already
          # attenuated, else these caps). `using` is a privileged-class scope and
          # can't be opened in quarantined; named caps must be granted.
          let opened = bad + b2i(ctx == "quar") + caps_bad(caps, 0, env)
          let inner = "priv"
          if ctx == "commit" {
            if att { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened), "commit", env, true, intersect(caps, avail, 0, []), seen) }
            else { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened), "commit", env, true, caps, seen) }
          } else {
            if att { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened), inner, env, true, intersect(caps, avail, 0, []), seen) }
            else { return check_stmts(bd, 0, St(tnt, tntc, ft, rt, opened), inner, env, true, caps, seen) }
          }
        }
        Call(nm, ar) => {
          let argctx = expr_bad_list(ar, 0, tnt, tntc, ctx)
          if is_sink(nm, env) {
            let notpriv = b2i(is_priv_class(ctx) == false)    # sink must be in privileged-class
            let tainted = b2i(taint_any(ar, tnt, ft, rt, env.smap, 0))  # sink args must be trusted
            let notcommit = b2i(is_irrev(nm, env) and ctx != "commit")  # irreversible effect needs commit
            let kbad = kind_bad(nm, env)                       # effect kind must be allowed by policy
            let attbad = b2i(att and includes(avail, nm) == false)  # capability attenuated away by `using`
            return St(tnt, tntc, ft, rt, bad + argctx + notpriv + tainted + notcommit + kbad + attbad + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen))
          } else {
            # non-sink: builtin / user-fn call. leak_bad(nd) checks a called
            # user-fn's body context-sensitively (discipline + implicit-flow).
            return St(tnt, tntc, ft, rt, bad + argctx + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen))
          }
        }
        If(c, tb, eb) => {
          let cbad = expr_bad(c, tnt, tntc, ctx) + b2i(taint_of(c, tnt, ft, rt, env.smap)) + leak_bad(c, tnt, ft, rt, ctx, env, att, avail, seen)   # no branch on tainted
          match check_stmts(tb, 0, St(tnt, tntc, ft, rt, bad + cbad), ctx, env, att, avail, seen) {
            St(t2, c2, f2, r2, b2) => { return check_stmts(eb, 0, St(t2, c2, f2, r2, b2), ctx, env, att, avail, seen) }
          }
        }
        While(c, wb) => {
          let cbad = expr_bad(c, tnt, tntc, ctx) + b2i(taint_of(c, tnt, ft, rt, env.smap)) + leak_bad(c, tnt, ft, rt, ctx, env, att, avail, seen)   # no loop on tainted
          return check_stmts(wb, 0, St(tnt, tntc, ft, rt, bad + cbad), ctx, env, att, avail, seen)
        }
        Match(scrut, arms) => {
          # no match on tainted data; THEN walk each arm's body (a sink/violation
          # inside an arm must be caught — was a soundness hole).
          let sbad = expr_bad(scrut, tnt, tntc, ctx) + b2i(taint_of(scrut, tnt, ft, rt, env.smap)) + leak_bad(scrut, tnt, ft, rt, ctx, env, att, avail, seen)
          return check_arms(arms, 0, St(tnt, tntc, ft, rt, bad + sbad), ctx, env, att, avail, seen)
        }
        Ret(e) => { return St(tnt, tntc, ft, rt, bad + expr_bad(e, tnt, tntc, ctx) + leak_bad(e, tnt, ft, rt, ctx, env, att, avail, seen)) }
        Fetch(src) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        Extract(ty, e, conf) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        Bin(op, l, r) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        RecLit(fnames, fvals) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        FieldAcc(rec, fname) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        ListLit(elems) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        MapLit(kexprs, vexprs) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        IndexAcc(cont, idx) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        VarRef(nm) => { return St(tnt, tntc, ft, rt, bad + expr_bad(nd, tnt, tntc, ctx) + leak_bad(nd, tnt, ft, rt, ctx, env, att, avail, seen)) }
        IntLit(v) => { return St(tnt, tntc, ft, rt, bad) }
        StrLit(sv) => { return St(tnt, tntc, ft, rt, bad) }
        BoolLit(bv) => { return St(tnt, tntc, ft, rt, bad) }
        Prog(ss) => { return St(tnt, tntc, ft, rt, bad) }
        FnDef(fname, ps, body) => { return St(tnt, tntc, ft, rt, bad) }  # bodies not inter-procedural here
        TypeDecl(tname, vnames, arities) => { return St(tnt, tntc, ft, rt, bad) }
        Import(mname) => { return St(tnt, tntc, ft, rt, bad) }
        Grant(names, mods) => { return St(tnt, tntc, ft, rt, bad) }
        Budget(n) => { return St(tnt, tntc, ft, rt, bad) }
        Allow(kinds) => { return St(tnt, tntc, ft, rt, bad) }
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
      let env = {sinks: collect_sinks(ss, 0, []), irrev: collect_irrev(ss, 0, []),
                 kinds: collect_kinds(ss, 0, []), allowed: find_allow(ss, 0),
                 haspolicy: has_allow(ss, 0), smap: build_smap(ss), ss: ss}
      return check_stmts(ss, 0, St([], [], [], [], 0), "top", env, false, [], [])
    }
    Let(nm, e) => { return St([], [], [], [], 0) }
    Quar(bd) => { return St([], [], [], [], 0) }
    Priv(bd) => { return St([], [], [], [], 0) }
    Commit(bd) => { return St([], [], [], [], 0) }
    Using(caps, bd) => { return St([], [], [], [], 0) }
    Fetch(src) => { return St([], [], [], [], 0) }
    Extract(ty, e, conf) => { return St([], [], [], [], 0) }
    Call(nm, ar) => { return St([], [], [], [], 0) }
    VarRef(nm) => { return St([], [], [], [], 0) }
    IntLit(v) => { return St([], [], [], [], 0) }
    FnDef(fname, ps, body) => { return St([], [], [], [], 0) }
    Ret(e) => { return St([], [], [], [], 0) }
    If(c, tb, eb) => { return St([], [], [], [], 0) }
    While(c, wb) => { return St([], [], [], [], 0) }
    Asgn(nm, e) => { return St([], [], [], [], 0) }
    Bin(op, l, r) => { return St([], [], [], [], 0) }
    RecLit(fnames, fvals) => { return St([], [], [], [], 0) }
    FieldAcc(rec, fname) => { return St([], [], [], [], 0) }
    ListLit(elems) => { return St([], [], [], [], 0) }
    MapLit(kexprs, vexprs) => { return St([], [], [], [], 0) }
    IndexAcc(cont, idx) => { return St([], [], [], [], 0) }
    TypeDecl(tname, vnames, arities) => { return St([], [], [], [], 0) }
    Match(scrut, arms) => { return St([], [], [], [], 0) }
    Import(mname) => { return St([], [], [], [], 0) }
    Grant(names, mods) => { return St([], [], [], [], 0) }
    StrLit(sv) => { return St([], [], [], [], 0) }
    BoolLit(bv) => { return St([], [], [], [], 0) }
    Budget(n) => { return St([], [], [], [], 0) }
    Allow(kinds) => { return St([], [], [], [], 0) }
  }
}

# ================= COST AXIS (second consequence axis) =================
# Static worst-case single-execution cost bound, mirroring eidos/cost.py:
# sequences SUM, if/match take MAX over branches, `while` with any cost is
# unbounded, an effect costs its capability's cost + its args, a user-fn call
# costs its body, recursion costs INF (via a `vis` visiting guard — a sound
# over-approximation; the Python checker's two-eval fixpoint is more precise for
# base-case-only-effect recursion, a documented divergence). Enforced only when
# the program declares `budget N`.
fn cost_inf() { return 1000000000 }
fn imax(a, b) { if a > b { return a } else { return b } }

# string -> int (for budget / cost values, which arrive as INT-token strings)
fn dig_val(c) { return index_of("0123456789", c) }
fn to_int(s) { return to_int_loop(s, 0, 0) }
fn to_int_loop(s, i, acc) {
  if i >= len(s) { return acc }
  else { return to_int_loop(s, i + 1, acc * 10 + dig_val(substring(s, i, i + 1))) }
}

# cost of one effect from its grant modifiers (the int after "cost", default 1)
fn mods_cost(mods, i) {
  if i >= len(mods) { return 1 }
  else {
    if mods[i] == "cost" { return to_int(mods[i + 1]) }
    else { return mods_cost(mods, i + 1) }
  }
}
fn add_costs(names, mods, j, acc) {
  if j >= len(names) { return acc }
  else {
    if is_effect_mods(mods[j]) { return add_costs(names, mods, j + 1, append(acc, mods_cost(mods[j], 0))) }
    else { return add_costs(names, mods, j + 1, acc) }
  }
}
# effect costs, parallel to collect_sinks' names (same effect-filtering order).
fn collect_costs(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      Grant(names, mods) => { return collect_costs(ss, i + 1, add_costs(names, mods, 0, acc)) }
      _ => { return collect_costs(ss, i + 1, acc) }
    }
  }
}
fn collect_fnames(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { return collect_fnames(ss, i + 1, append(acc, fname)) }
      _ => { return collect_fnames(ss, i + 1, acc) }
    }
  }
}
fn collect_fbodies(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { return collect_fbodies(ss, i + 1, append(acc, body)) }
      _ => { return collect_fbodies(ss, i + 1, acc) }
    }
  }
}
fn find_budget(ss, i) {
  if i >= len(ss) { return 0 - 1 }
  else {
    match ss[i] {
      Budget(n) => { return to_int(n) }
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
  if i >= len(xs) { return 0 }
  else { return cost_expr(xs[i], cx, vis) + cost_expr_list(xs, i + 1, cx, vis) }
}
# A call: effect -> capability cost + args; user fn -> body cost; builtin/unknown
# -> args' cost. `vis` is the recursion-assumption map (record {names, vals});
# a recursive re-entry returns the current assumption, and a fresh fn is resolved
# by the two-eval cost fixpoint (mirrors eidos/cost.py: a1 assuming recursion
# costs 0, a2 assuming it costs a1; if they agree a1 is exact — a base-case-only
# effect fires once -> finite — else an effect on the recursive path -> INF).
fn cost_call(nm, ar, cx, vis) {
  let ac = cost_expr_list(ar, 0, cx, vis)
  let ai = find_index(vis.names, nm)
  if ai >= 0 { return ac + vis.vals[ai] }     # recursive re-entry: current assumption
  else {
    let fi = find_index(cx.fnames, nm)
    if fi >= 0 {
      let vis1 = {names: concat([nm], vis.names), vals: concat([0], vis.vals)}
      let b1 = cost_stmts(cx.fbodies[fi], 0, cx, vis1)
      let vis2 = {names: concat([nm], vis.names), vals: concat([b1], vis.vals)}
      let b2 = cost_stmts(cx.fbodies[fi], 0, cx, vis2)
      if b1 == b2 { return ac + b1 } else { return ac + cost_inf() }
    } else {
      let ci = find_index(cx.cnames, nm)
      if ci >= 0 { return ac + cx.ccosts[ci] } else { return ac }
    }
  }
}
fn max_arms(arms, i, cx, vis) {
  if i >= len(arms) { return 0 }
  else { return imax(cost_stmts(arms[i].body, 0, cx, vis), max_arms(arms, i + 1, cx, vis)) }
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
      if cost_expr(c, cx, vis) > 0 or cost_stmts(wb, 0, cx, vis) > 0 { return cost_inf() }
      else { return 0 }
    }
    Match(scrut, arms) => { return cost_expr(scrut, cx, vis) + max_arms(arms, 0, cx, vis) }
    _ => { return cost_expr(nd, cx, vis) }
  }
}
fn cost_stmts(ss, i, cx, vis) {
  if i >= len(ss) { return 0 }
  else { return cost_stmt(ss[i], cx, vis) + cost_stmts(ss, i + 1, cx, vis) }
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
      if bud < 0 { return 0 }
      else {
        let cx = {fnames: collect_fnames(ss, 0, []), fbodies: collect_fbodies(ss, 0, []),
                  cnames: collect_sinks(ss, 0, []), ccosts: collect_costs(ss, 0, [])}
        if cost_stmts(ss, 0, cx, {names: [], vals: []}) > bud { return 1 } else { return 0 }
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
fn imin(a, b) { if a < b { return a } else { return b } }

# required confidence of an effect from its `confidence N` modifier (default 0).
fn mods_creq(mods, i) {
  if i >= len(mods) { return 0 }
  else {
    if mods[i] == "confidence" { return to_int(mods[i + 1]) }
    else { return mods_creq(mods, i + 1) }
  }
}
fn add_creq(names, mods, j, acc) {
  if j >= len(names) { return acc }
  else {
    if is_effect_mods(mods[j]) { return add_creq(names, mods, j + 1, append(acc, mods_creq(mods[j], 0))) }
    else { return add_creq(names, mods, j + 1, acc) }
  }
}
# required confidences, parallel to collect_sinks' names.
fn collect_creq(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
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
fn hundreds(n, acc) { if n <= 0 { return acc } else { return hundreds(n - 1, append(acc, 100)) } }
fn cret_lookup(nm, rq) {
  let idx = find_index(rq.fnames, nm)
  if idx >= 0 { if idx < len(rq.cret) { return rq.cret[idx] } else { return 100 } } else { return 100 }
}
fn cret_arms(arms, i, cn, cv, rq) {
  if i >= len(arms) { return 100 }
  else { return imin(cret_body(arms[i].body, 0, cn, cv, rq), cret_arms(arms, i + 1, cn, cv, rq)) }
}
fn cret_body(body, i, cn, cv, rq) {
  if i >= len(body) { return 100 }
  else {
    match body[i] {
      Let(nm, e) => { return cret_body(body, i + 1, concat([nm], cn), concat([conf_of(e, cn, cv, rq)], cv), rq) }
      Asgn(nm, e) => { return cret_body(body, i + 1, concat([nm], cn), concat([conf_of(e, cn, cv, rq)], cv), rq) }
      Ret(e) => { return imin(conf_of(e, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      If(c, tb, eb) => { return imin(imin(cret_body(tb, 0, cn, cv, rq), cret_body(eb, 0, cn, cv, rq)), cret_body(body, i + 1, cn, cv, rq)) }
      While(c, wb) => { return imin(cret_body(wb, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      Match(scrut, arms) => { return imin(cret_arms(arms, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      Quar(bd) => { return imin(cret_body(bd, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      Priv(bd) => { return imin(cret_body(bd, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      Commit(bd) => { return imin(cret_body(bd, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      Using(caps, bd) => { return imin(cret_body(bd, 0, cn, cv, rq), cret_body(body, i + 1, cn, cv, rq)) }
      _ => { return cret_body(body, i + 1, cn, cv, rq) }
    }
  }
}
fn build_cret(ss, i, acc, rq) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { return build_cret(ss, i + 1, append(acc, cret_body(body, 0, [], [], rq)), rq) }
      _ => { return build_cret(ss, i + 1, acc, rq) }
    }
  }
}
fn cret_eq(a, b, i) { if i >= len(a) { return true } else { if a[i] == b[i] { return cret_eq(a, b, i + 1) } else { return false } } }
# Fixpoint (monotone DECREASE): a fn returning another fn's result only learns the
# lower floor once that callee's cret is known. Confidence only drops, so it converges.
fn build_cret_fix(ss, fnames, prev) {
  let rq = {names: [], reqs: [], fnames: fnames, flowset: [], cret: prev}
  let next = build_cret(ss, 0, [], rq)
  if len(next) == len(prev) and cret_eq(next, prev, 0) { return next } else { return build_cret_fix(ss, fnames, next) }
}

fn conf_of(e, cn, cv, rq) {
  match e {
    Extract(ty, inner, conf) => { return to_int(conf) }
    VarRef(nm) => {
      let idx = find_index(cn, nm)
      if idx >= 0 { return cv[idx] } else { return 100 }
    }
    Bin(op, l, r) => { return imin(conf_of(l, cn, cv, rq), conf_of(r, cn, cv, rq)) }
    Call(nm, ar) => {
      if includes(rq.fnames, nm) { return imin(conf_flow_min(ar, nm, 0, cn, cv, rq), cret_lookup(nm, rq)) }
      else { return conf_min_list(ar, 0, cn, cv, rq) }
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
  if i >= len(xs) { return 100 }
  else { return imin(conf_of(xs[i], cn, cv, rq), conf_min_list(xs, i + 1, cn, cv, rq)) }
}
# MIN over the args at FLOWING param positions of fn `nm` (default 100).
fn conf_flow_min(ar, nm, i, cn, cv, rq) {
  if i >= len(ar) { return 100 }
  else {
    if includes(rq.flowset, nm + "#" + i) { return imin(conf_of(ar[i], cn, cv, rq), conf_flow_min(ar, nm, i + 1, cn, cv, rq)) }
    else { return conf_flow_min(ar, nm, i + 1, cn, cv, rq) }
  }
}
# violations from an effect's args: each floor must be >= the required floor.
fn conf_args_bad(ar, i, req, cn, cv, rq) {
  if i >= len(ar) { return 0 }
  else { return b2i(conf_of(ar[i], cn, cv, rq) < req) + conf_args_bad(ar, i + 1, req, cn, cv, rq) }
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
          if includes(rq.names, nm) {
            return Cst(cn, cv, bad + conf_args_bad(ar, 0, req_of(nm, rq), cn, cv, rq))
          } else { return Cst(cn, cv, bad) }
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
  if i >= len(arms) { return cst }
  else {
    match conf_stmts(arms[i].body, 0, cst, rq) {
      Cst(cn, cv, b) => { return conf_arms(arms, i + 1, Cst(cn, cv, b), rq) }
    }
  }
}
fn conf_stmts(ss, i, cst, rq) {
  if i >= len(ss) { return cst }
  else {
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
      let rq = {names: collect_sinks(ss, 0, []), reqs: collect_creq(ss, 0, []),
                fnames: sm.names, flowset: sm.flowset, cret: cret}
      match conf_stmts(ss, 0, Cst([], [], 0), rq) {
        Cst(cn, cv, b) => { if b > 0 { return 1 } else { return 0 } }
      }
    }
    _ => { return 0 }
  }
}

let src = loadSource("input.do")
let tree = parse_program(lex(src))
let result = check_program(tree)
let cbad = cost_check(tree)
let confbad = conf_check(tree)
privileged {
  match result {
    St(t, c, f, r, b) => {
      if b == 0 and cbad == 0 and confbad == 0 { emit("SAFE") } else { emit("UNSAFE") }
    }
  }
}
