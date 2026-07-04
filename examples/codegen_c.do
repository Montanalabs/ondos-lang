# codegen_c.do — the NATIVE (C) back-end of the self-hosted Eidos compiler, in
# Eidos. Walks the eidos_ast AST and emits a C program (against the runtime shim
# native-codegen/runtime/eidos_rt.h) instead of bytecode — the rung that lets an
# Eidos program become a standalone native executable with no Rust VM and no
# Python. Phase 1 coverage = the injection-safety subset: let / int|str|bool /
# arithmetic / fetch / extract (+ closed-type domains) / quarantined|privileged|
# commit / effect calls. (Functions, control flow, and containers are Phase 2.)
import eidos_ast

# --- C string building --------------------------------------------------------
fn c_escape(s, i, acc) {
  if i >= len(s) { return acc }
  else {
    let c = substring(s, i, i + 1)
    if c == "\"" { return c_escape(s, i + 1, acc + "\\\"") }
    else {
      if c == "\\" { return c_escape(s, i + 1, acc + "\\\\") }
      else {
        if c == "\n" { return c_escape(s, i + 1, acc + "\\n") }
        else { return c_escape(s, i + 1, acc + c) }
      }
    }
  }
}
fn cstr(s) { return "\"" + c_escape(s, 0, "") + "\"" }
fn int_str(n) { return "" + n }

# A Capitalized name is a nullary enum variant used as a literal (same heuristic
# the bytecode codegen uses); lowercase is a local variable.
fn is_variant(name) {
  let c = substring(name, 0, 1)
  return c >= "A" and c <= "Z"
}

# --- sink collection (which Call names are effects) ----------------------------
# A granted capability is a sink unless its modifiers mark it a `trusted` read or
# an `input` source (mirrors checker3's collect_sinks).
fn mods_is_sink(mods) {
  return includes(mods, "trusted") == false and includes(mods, "input") == false
}
fn add_sinks(names, mods, j, acc) {
  if j >= len(names) { return acc }
  else {
    if mods_is_sink(mods[j]) { return add_sinks(names, mods, j + 1, append(acc, names[j])) }
    else { return add_sinks(names, mods, j + 1, acc) }
  }
}
fn collect_sinks(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      Grant(names, mods) => { return collect_sinks(ss, i + 1, add_sinks(names, mods, 0, acc)) }
      _ => { return collect_sinks(ss, i + 1, acc) }
    }
  }
}

# --- closed-type domain arrays (for extract<T>) -------------------------------
fn all_nullary(arities, i) {
  if i >= len(arities) { return true }
  else { if arities[i] == 0 { return all_nullary(arities, i + 1) } else { return false } }
}
fn quoted_join(xs, i) {
  if i >= len(xs) { return "" }
  else {
    if i == 0 { return cstr(xs[i]) + quoted_join(xs, i + 1) }
    else { return ", " + cstr(xs[i]) + quoted_join(xs, i + 1) }
  }
}
fn emit_domains(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      TypeDecl(tname, vnames, arities) => {
        if all_nullary(arities, 0) {
          return emit_domains(ss, i + 1, acc + "static const char *const " + tname + "_domain[] = { " + quoted_join(vnames, 0) + " };\n")
        } else { return emit_domains(ss, i + 1, acc) }
      }
      _ => { return emit_domains(ss, i + 1, acc) }
    }
  }
}

# --- expressions --------------------------------------------------------------
fn c_binop(op) {
  if op == "+" { return "ei_add" }
  else { if op == "-" { return "ei_sub" }
  else { if op == "*" { return "ei_mul" }
  else { return "ei_add" } } }   # comparisons are Phase 2
}
fn gen_expr(nd, sinks) {
  match nd {
    IntLit(v) => { return "ei_int(" + v + ")" }
    StrLit(sv) => { return "ei_str(" + cstr(sv) + ")" }
    BoolLit(bv) => { if bv == "true" { return "ei_bool(1)" } else { return "ei_bool(0)" } }
    VarRef(nm) => {
      if is_variant(nm) { return "ei_enum(" + cstr(nm) + ")" }
      else { return "v_" + nm }
    }
    Bin(op, l, r) => { return c_binop(op) + "(" + gen_expr(l, sinks) + ", " + gen_expr(r, sinks) + ")" }
    Fetch(src) => { return "ei_fetch(" + cstr(src) + ")" }
    Extract(ty, e, conf) => {
      return "ei_extract(" + gen_expr(e, sinks) + ", " + ty + "_domain, (int)(sizeof(" + ty + "_domain)/sizeof(*" + ty + "_domain)))"
    }
    _ => { return "ei_unit() /* expr Phase 2 */" }
  }
}

# --- effect (sink) calls ------------------------------------------------------
fn gen_arglist(ar, i, sinks) {
  if i >= len(ar) { return "" }
  else {
    if i == 0 { return gen_expr(ar[i], sinks) + gen_arglist(ar, i + 1, sinks) }
    else { return ", " + gen_expr(ar[i], sinks) + gen_arglist(ar, i + 1, sinks) }
  }
}
fn gen_call_stmt(nm, ar, sinks) {
  if includes(sinks, nm) {
    if len(ar) == 0 { return "  ei_effect(" + cstr(nm) + ", 0, 0);\n" }
    else {
      return "  { Value _args[] = { " + gen_arglist(ar, 0, sinks) + " };\n    ei_effect(" + cstr(nm) + ", " + int_str(len(ar)) + ", _args); }\n"
    }
  } else { return "  /* call " + nm + " (non-effect; Phase 2) */\n" }
}

# --- statements ---------------------------------------------------------------
fn gen_stmts(ss, i, acc, sinks) {
  if i >= len(ss) { return acc }
  else { return gen_stmts(ss, i + 1, acc + gen_stmt(ss[i], sinks), sinks) }
}
fn gen_stmt(nd, sinks) {
  match nd {
    Let(nm, e) => { return "  Value v_" + nm + " = " + gen_expr(e, sinks) + ";\n" }
    Asgn(nm, e) => { return "  v_" + nm + " = " + gen_expr(e, sinks) + ";\n" }
    Call(nm, ar) => { return gen_call_stmt(nm, ar, sinks) }
    Quar(bd) => { return gen_stmts(bd, 0, "", sinks) }
    Priv(bd) => { return gen_stmts(bd, 0, "", sinks) }
    Commit(bd) => { return gen_stmts(bd, 0, "", sinks) }
    Using(caps, bd) => { return gen_stmts(bd, 0, "", sinks) }
    _ => { return "" }   # grants / typedecls / imports / Phase-2 nodes: no code
  }
}

# --- program ------------------------------------------------------------------
fn emit_program(ss) {
  let sinks = collect_sinks(ss, 0, [])
  let doms = emit_domains(ss, 0, "")
  let body = gen_stmts(ss, 0, "", sinks)
  return "#include \"eidos_rt.h\"\n" + doms + "int main(void) {\n  ei_trace_start();\n" + body + "  ei_trace_end();\n  return 0;\n}\n"
}
fn compile_c(src) {
  match parse_program(lex(src)) {
    Prog(ss) => { return emit_program(ss) }
    _ => { return "" }
  }
}
