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
  else { if op == "==" { return "ei_eq" }
  else { if op == "!=" { return "ei_ne" }
  else { if op == "<" { return "ei_lt" }
  else { if op == "<=" { return "ei_le" }
  else { if op == ">" { return "ei_gt" }
  else { if op == ">=" { return "ei_ge" }
  else { return "ei_add" } } } } } } } } }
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
    Bin(op, l, r) => {
      # `and`/`or` map to C &&/|| so short-circuit evaluation is preserved.
      if op == "and" { return "ei_bool(ei_truthy(" + gen_expr(l, sinks) + ") && ei_truthy(" + gen_expr(r, sinks) + "))" }
      else {
        if op == "or" { return "ei_bool(ei_truthy(" + gen_expr(l, sinks) + ") || ei_truthy(" + gen_expr(r, sinks) + "))" }
        else { return c_binop(op) + "(" + gen_expr(l, sinks) + ", " + gen_expr(r, sinks) + ")" }
      }
    }
    Call(nm, ar) => {
      if is_variant(nm) {
        # enum construction with payloads (nullary variants arrive as VarRef)
        if len(ar) == 0 { return "ei_enum(" + cstr(nm) + ")" }
        else { return "ei_enumv(" + cstr(nm) + ", (Value[]){" + gen_arglist(ar, 0, sinks) + "}, " + int_str(len(ar)) + ")" }
      } else { return gen_builtin_or_call(nm, ar, sinks) }
    }
    RecLit(fnames, fvals) => {
      if len(fnames) == 0 { return "ei_rec(0, 0, 0)" }
      else { return "ei_rec((const char*[]){" + quoted_join(fnames, 0) + "}, (Value[]){" + gen_arglist(fvals, 0, sinks) + "}, " + int_str(len(fnames)) + ")" }
    }
    FieldAcc(rec, fname) => { return "ei_field(" + gen_expr(rec, sinks) + ", " + cstr(fname) + ")" }
    ListLit(elems) => {
      if len(elems) == 0 { return "ei_list(0, 0)" }
      else { return "ei_list((Value[]){" + gen_arglist(elems, 0, sinks) + "}, " + int_str(len(elems)) + ")" }
    }
    IndexAcc(cont, idx) => { return "ei_index(" + gen_expr(cont, sinks) + ", " + gen_expr(idx, sinks) + ")" }
    MapLit(kexprs, vexprs) => {
      if len(kexprs) == 0 { return "ei_map(0, 0, 0)" }
      else { return "ei_map((Value[]){" + gen_arglist(kexprs, 0, sinks) + "}, (Value[]){" + gen_arglist(vexprs, 0, sinks) + "}, " + int_str(len(kexprs)) + ")" }
    }
    Fetch(src) => { return "ei_fetch(" + cstr(src) + ")" }
    Extract(ty, e, conf) => {
      return "ei_extract(" + gen_expr(e, sinks) + ", " + ty + "_domain, (int)(sizeof(" + ty + "_domain)/sizeof(*" + ty + "_domain)))"
    }
    _ => { return "ei_unit() /* expr Phase 2 */" }
  }
}

# builtins we have runtime support for; anything else is a user-fn call.
fn gen_builtin_or_call(nm, ar, sinks) {
  if nm == "len" { return "ei_len(" + gen_expr(ar[0], sinks) + ")" }
  else { if nm == "append" { return "ei_append(" + gen_expr(ar[0], sinks) + ", " + gen_expr(ar[1], sinks) + ")" }
  else { if nm == "has_key" { return "ei_has_key(" + gen_expr(ar[0], sinks) + ", " + gen_expr(ar[1], sinks) + ")" }
  else { if nm == "get_or" { return "ei_get_or(" + gen_expr(ar[0], sinks) + ", " + gen_expr(ar[1], sinks) + ", " + gen_expr(ar[2], sinks) + ")" }
  else { return "f_" + nm + "(" + gen_arglist(ar, 0, sinks) + ")" } } } }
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
  } else {
    if is_variant(nm) { return "  /* enum ctor stmt (Phase 2) */\n" }
    else { return "  f_" + nm + "(" + gen_arglist(ar, 0, sinks) + ");\n" }   # user-fn call as a statement
  }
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
    Ret(e) => { return "  return " + gen_expr(e, sinks) + ";\n" }
    If(c, tb, eb) => {
      return "  if (ei_truthy(" + gen_expr(c, sinks) + ")) {\n" + gen_stmts(tb, 0, "", sinks) + "  } else {\n" + gen_stmts(eb, 0, "", sinks) + "  }\n"
    }
    While(c, wb) => {
      return "  while (ei_truthy(" + gen_expr(c, sinks) + ")) {\n" + gen_stmts(wb, 0, "", sinks) + "  }\n"
    }
    Match(scrut, arms) => { return gen_match(scrut, arms, sinks) }
    Quar(bd) => { return gen_stmts(bd, 0, "", sinks) }
    Priv(bd) => { return gen_stmts(bd, 0, "", sinks) }
    Commit(bd) => { return gen_stmts(bd, 0, "", sinks) }
    Using(caps, bd) => { return gen_stmts(bd, 0, "", sinks) }
    _ => { return "" }   # FnDefs handled at program level; grants/typedecls/imports emit nothing
  }
}

# --- match (lowered to a tag-dispatch if/else chain) --------------------------
# arm = { pname, binds, body }. Payload vars bind via ei_payload(_m, idx). A `_`
# arm is the else. Each match scopes its scrutinee as `_m` in its own C block, so
# nested matches shadow safely.
fn gen_binds(binds, i) {
  if i >= len(binds) { return "" }
  else { return "    Value v_" + binds[i] + " = ei_payload(_m, " + int_str(i) + ");\n" + gen_binds(binds, i + 1) }
}
fn gen_arm(arm, i, sinks) {
  if arm.pname == "_" {
    if i == 0 { return "  if (1) {\n" + gen_stmts(arm.body, 0, "", sinks) + "  }\n" }
    else { return "  else {\n" + gen_stmts(arm.body, 0, "", sinks) + "  }\n" }
  } else {
    if i == 0 {
      return "  if (strcmp(ei_enum_tag(_m), " + cstr(arm.pname) + ") == 0) {\n" + gen_binds(arm.binds, 0) + gen_stmts(arm.body, 0, "", sinks) + "  }\n"
    } else {
      return "  else if (strcmp(ei_enum_tag(_m), " + cstr(arm.pname) + ") == 0) {\n" + gen_binds(arm.binds, 0) + gen_stmts(arm.body, 0, "", sinks) + "  }\n"
    }
  }
}
fn gen_arms(arms, i, sinks) {
  if i >= len(arms) { return "" }
  else { return gen_arm(arms[i], i, sinks) + gen_arms(arms, i + 1, sinks) }
}
fn gen_match(scrut, arms, sinks) {
  return "  { Value _m = " + gen_expr(scrut, sinks) + ";\n" + gen_arms(arms, 0, sinks) + "  }\n"
}

# --- functions ----------------------------------------------------------------
# Each Eidos `fn f(a, b) { ... }` becomes `Value f_f(Value v_a, Value v_b)`. A
# trailing `return ei_unit();` covers fall-through (a fn with no explicit return).
fn params_join(ps, i) {
  if i >= len(ps) { return "" }
  else {
    if i == 0 { return "Value v_" + ps[i] + params_join(ps, i + 1) }
    else { return ", Value v_" + ps[i] + params_join(ps, i + 1) }
  }
}
fn params_decl(ps) {
  if len(ps) == 0 { return "void" } else { return params_join(ps, 0) }
}
fn gen_protos(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { return gen_protos(ss, i + 1, acc + "Value f_" + fname + "(" + params_decl(ps) + ");\n") }
      _ => { return gen_protos(ss, i + 1, acc) }
    }
  }
}
fn gen_fndefs(ss, i, acc, sinks) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        return gen_fndefs(ss, i + 1, acc + "Value f_" + fname + "(" + params_decl(ps) + ") {\n" + gen_stmts(body, 0, "", sinks) + "  return ei_unit();\n}\n", sinks)
      }
      _ => { return gen_fndefs(ss, i + 1, acc, sinks) }
    }
  }
}

# --- program ------------------------------------------------------------------
fn emit_program(ss) {
  let sinks = collect_sinks(ss, 0, [])
  let doms = emit_domains(ss, 0, "")
  let protos = gen_protos(ss, 0, "")
  let fns = gen_fndefs(ss, 0, "", sinks)
  let body = gen_stmts(ss, 0, "", sinks)
  return "#include \"eidos_rt.h\"\n" + doms + protos + fns + "int main(void) {\n  ei_trace_start();\n" + body + "  ei_trace_end();\n  return 0;\n}\n"
}
fn compile_c(src) {
  match parse_program(lex(src)) {
    Prog(ss) => { return emit_program(ss) }
    _ => { return "" }
  }
}
