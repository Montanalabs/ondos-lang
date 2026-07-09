#! The native (C) back-end: walks the ondos_ast AST and emits C against the runtime
#! shim (native-codegen/runtime/ondos_rt.h), plus module-import resolution.
#! @pure

# codegen_c.os — the NATIVE (C) back-end of the self-hosted Ondos compiler, in
# Ondos. Walks the ondos_ast AST and emits a C program (against the runtime shim
# native-codegen/runtime/ondos_rt.h) instead of bytecode — the rung that lets an
# Ondos program become a standalone native executable with no Rust VM and no
# Python. Phase 1 coverage = the injection-safety subset: let / int|str|bool /
# arithmetic / fetch / extract (+ closed-type domains) / quarantined|privileged|
# commit / effect calls. (Functions, control flow, and containers are Phase 2.)
import ondos_ast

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
# ptypes[i] is variant i's list of payload type-names; a variant is nullary when
# that list is empty, and a whole type is nullary when every variant is.
fn all_nullary(ptypess, i) {
  if i >= len(ptypess) { return true }
  else { if len(ptypess[i]) == 0 { return all_nullary(ptypess, i + 1) } else { return false } }
}
fn quoted_join(xs, i) {
  if i >= len(xs) { return "" }
  else {
    if i == 0 { return cstr(xs[i]) + quoted_join(xs, i + 1) }
    else { return ", " + cstr(xs[i]) + quoted_join(xs, i + 1) }
  }
}
# Flat name domains for ALL-NULLARY closed types (the fast `ei_extract` path).
fn emit_domains(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      TypeDecl(tname, vnames, ptypes) => {
        if all_nullary(ptypes, 0) {
          return emit_domains(ss, i + 1, acc + "static const char *const " + tname + "_domain[] = { " + quoted_join(vnames, 0) + " };\n")
        } else { return emit_domains(ss, i + 1, acc) }
      }
      _ => { return emit_domains(ss, i + 1, acc) }
    }
  }
}

# --- typed closed-type descriptors (for extract<T> where T carries payloads) ---
# A closed type's variants and payload TYPES are emitted as EiType/EiVariant tables
# so the runtime can parse `Head(a, b)` and validate each payload recursively. Only
# genuinely CLOSED types get a descriptor: every transitive payload must itself be a
# declared closed type. That excludes ordinary ADTs (whose payload slots are field
# names, not types) — so we never emit a dangling `&fieldname_type`.
fn has_type(ss, tname, i) {
  if i >= len(ss) { return false }
  else {
    match ss[i] {
      TypeDecl(t, vn, pt) => { if t == tname { return true } else { return has_type(ss, tname, i + 1) } }
      _ => { return has_type(ss, tname, i + 1) }
    }
  }
}
fn get_vnames(ss, tname, i) {
  if i >= len(ss) { return [] }
  else {
    match ss[i] {
      TypeDecl(t, vn, pt) => { if t == tname { return vn } else { return get_vnames(ss, tname, i + 1) } }
      _ => { return get_vnames(ss, tname, i + 1) }
    }
  }
}
fn get_ptypes(ss, tname, i) {
  if i >= len(ss) { return [] }
  else {
    match ss[i] {
      TypeDecl(t, vn, pt) => { if t == tname { return pt } else { return get_ptypes(ss, tname, i + 1) } }
      _ => { return get_ptypes(ss, tname, i + 1) }
    }
  }
}
# A type is closed iff every variant's every payload name is itself a closed type.
# `seen` breaks cycles (a recursive type is closed w.r.t. itself).
fn is_closed(ss, tname, seen) {
  if includes(seen, tname) { return true }
  else {
    if has_type(ss, tname, 0) { return variants_closed(ss, get_ptypes(ss, tname, 0), 0, append(seen, tname)) }
    else { return false }
  }
}
fn variants_closed(ss, ptypess, i, seen) {
  if i >= len(ptypess) { return true }
  else {
    if payloads_closed(ss, ptypess[i], 0, seen) { return variants_closed(ss, ptypess, i + 1, seen) }
    else { return false }
  }
}
fn payloads_closed(ss, pl, j, seen) {
  if j >= len(pl) { return true }
  else {
    if is_closed(ss, pl[j], seen) { return payloads_closed(ss, pl, j + 1, seen) }
    else { return false }
  }
}
# The closed types with payloads that may be extract targets (-> ei_extract_typed).
fn payload_roots(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      TypeDecl(tname, vnames, ptypes) => {
        if all_nullary(ptypes, 0) { return payload_roots(ss, i + 1, acc) }
        else {
          if is_closed(ss, tname, []) { return payload_roots(ss, i + 1, append(acc, tname)) }
          else { return payload_roots(ss, i + 1, acc) }
        }
      }
      _ => { return payload_roots(ss, i + 1, acc) }
    }
  }
}
# Descriptor set: each payload-carrying closed type plus, transitively, its payload
# types (so a nullary payload type like `Tier` also gets a descriptor).
fn desc_set(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      TypeDecl(tname, vnames, ptypes) => {
        if all_nullary(ptypes, 0) { return desc_set(ss, i + 1, acc) }
        else {
          if is_closed(ss, tname, []) { return desc_set(ss, i + 1, add_closure(ss, tname, acc)) }
          else { return desc_set(ss, i + 1, acc) }
        }
      }
      _ => { return desc_set(ss, i + 1, acc) }
    }
  }
}
fn add_closure(ss, tname, set) {
  if includes(set, tname) { return set }
  else { return add_variants(ss, get_ptypes(ss, tname, 0), 0, append(set, tname)) }
}
fn add_variants(ss, ptypess, i, set) {
  if i >= len(ptypess) { return set }
  else { return add_variants(ss, ptypess, i + 1, add_payloads(ss, ptypess[i], 0, set)) }
}
fn add_payloads(ss, pl, j, set) {
  if j >= len(pl) { return set }
  else { return add_payloads(ss, pl, j + 1, add_closure(ss, pl[j], set)) }
}
# Emit forward declarations, then the descriptor definitions, for the whole set.
fn emit_fwds(set, i) {
  if i >= len(set) { return "" }
  else { return "static const EiType " + set[i] + "_type;\n" + emit_fwds(set, i + 1) }
}
fn ptype_refs(pl, i) {
  if i >= len(pl) { return "" }
  else {
    if i == 0 { return "&" + pl[i] + "_type" + ptype_refs(pl, i + 1) }
    else { return ", &" + pl[i] + "_type" + ptype_refs(pl, i + 1) }
  }
}
fn arg_arrays(tname, vnames, ptypess, i) {
  if i >= len(vnames) { return "" }
  else {
    if len(ptypess[i]) == 0 { return arg_arrays(tname, vnames, ptypess, i + 1) }
    else {
      return "static const EiType *const " + tname + "_" + vnames[i] + "_args[] = { " + ptype_refs(ptypess[i], 0) + " };\n"
           + arg_arrays(tname, vnames, ptypess, i + 1)
    }
  }
}
fn variant_rows(tname, vnames, ptypess, i) {
  if i >= len(vnames) { return "" }
  else {
    if len(ptypess[i]) == 0 {
      return "{ " + cstr(vnames[i]) + ", 0, 0 }, " + variant_rows(tname, vnames, ptypess, i + 1)
    } else {
      return "{ " + cstr(vnames[i]) + ", " + int_str(len(ptypess[i])) + ", " + tname + "_" + vnames[i] + "_args }, "
           + variant_rows(tname, vnames, ptypess, i + 1)
    }
  }
}
fn emit_descs(ss, set, i) {
  if i >= len(set) { return "" }
  else {
    let tname = set[i]
    let vnames = get_vnames(ss, tname, 0)
    let ptypess = get_ptypes(ss, tname, 0)
    return arg_arrays(tname, vnames, ptypess, 0)
         + "static const EiVariant " + tname + "_vs[] = { " + variant_rows(tname, vnames, ptypess, 0) + "};\n"
         + "static const EiType " + tname + "_type = { " + int_str(len(vnames)) + ", " + tname + "_vs };\n"
         + emit_descs(ss, set, i + 1)
  }
}

# --- expressions --------------------------------------------------------------
fn c_binop(op) {
  if op == "+" { return "ei_add" }
  else { if op == "-" { return "ei_sub" }
  else { if op == "*" { return "ei_mul" }
  else { if op == "/" { return "ei_div" }
  else { if op == "==" { return "ei_eq" }
  else { if op == "!=" { return "ei_ne" }
  else { if op == "<" { return "ei_lt" }
  else { if op == "<=" { return "ei_le" }
  else { if op == ">" { return "ei_gt" }
  else { if op == ">=" { return "ei_ge" }
  else { return "ei_add" } } } } } } } } } }
}
# Scale a decimal literal like "10.50" to its fixed-point int string "105000"
# (scale 4). Built with string ops (no str_to_int here) and leading zeros
# stripped so the emitted C integer is never misread as octal.
fn dec_pad4(fp) {
  if len(fp) >= 4 { return substring(fp, 0, 4) } else { return dec_pad4(fp + "0") }
}
fn dec_strip0(s) {
  if len(s) <= 1 { return s } else {
    if char_at(s, 0) == "0" { return dec_strip0(substring(s, 1, len(s))) } else { return s }
  }
}
fn dec_scaled(v) {
  let dot = index_of(v, ".")
  return dec_strip0(substring(v, 0, dot) + dec_pad4(substring(v, dot + 1, len(v))))
}
## Generate the C expression for an AST expression node (literals, operators,
## calls, enum/record/list/map construction, field/index access, fetch, extract).
## @param nd — an expression `Node`
## @param cx — codegen context `{sinks, fns}`
## @returns — the C expression string
## @pure
fn gen_expr(nd, cx) {
  match nd {
    IntLit(v) => { return "ei_int(" + v + ")" }
    DecLit(v) => { return "ei_dec(" + dec_scaled(v) + ")" }
    StrLit(sv) => { return "ei_str(" + cstr(sv) + ")" }
    BoolLit(bv) => { if bv == "true" { return "ei_bool(1)" } else { return "ei_bool(0)" } }
    VarRef(nm) => {
      if is_variant(nm) { return "ei_enum(" + cstr(nm) + ")" }
      else {
        # a bare function name used as a VALUE -> a first-class function value
        if includes(cx.fns, nm) { return "ei_fn(" + cstr(nm) + ", (void*)f_" + nm + ")" }
        else { return "v_" + nm }
      }
    }
    Bin(op, l, r) => {
      # `and`/`or` map to C &&/|| so short-circuit evaluation is preserved.
      if op == "and" { return "ei_bool(ei_truthy(" + gen_expr(l, cx) + ") && ei_truthy(" + gen_expr(r, cx) + "))" }
      else {
        if op == "or" { return "ei_bool(ei_truthy(" + gen_expr(l, cx) + ") || ei_truthy(" + gen_expr(r, cx) + "))" }
        else { return c_binop(op) + "(" + gen_expr(l, cx) + ", " + gen_expr(r, cx) + ")" }
      }
    }
    Call(nm, ar) => {
      if is_variant(nm) {
        # enum construction with payloads (nullary variants arrive as VarRef)
        if len(ar) == 0 { return "ei_enum(" + cstr(nm) + ")" }
        else { return "ei_enumv(" + cstr(nm) + ", (Value[]){" + gen_arglist(ar, 0, cx) + "}, " + int_str(len(ar)) + ")" }
      } else { return gen_callexpr(nm, ar, cx) }
    }
    RecLit(fnames, fvals) => {
      if len(fnames) == 0 { return "ei_rec(0, 0, 0)" }
      else { return "ei_rec((const char*[]){" + quoted_join(fnames, 0) + "}, (Value[]){" + gen_arglist(fvals, 0, cx) + "}, " + int_str(len(fnames)) + ")" }
    }
    FieldAcc(rec, fname) => { return "ei_field(" + gen_expr(rec, cx) + ", " + cstr(fname) + ")" }
    ListLit(elems) => {
      if len(elems) == 0 { return "ei_list(0, 0)" }
      else { return "ei_list((Value[]){" + gen_arglist(elems, 0, cx) + "}, " + int_str(len(elems)) + ")" }
    }
    IndexAcc(cont, idx) => { return "ei_index(" + gen_expr(cont, cx) + ", " + gen_expr(idx, cx) + ")" }
    MapLit(kexprs, vexprs) => {
      if len(kexprs) == 0 { return "ei_map(0, 0, 0)" }
      else { return "ei_map((Value[]){" + gen_arglist(kexprs, 0, cx) + "}, (Value[]){" + gen_arglist(vexprs, 0, cx) + "}, " + int_str(len(kexprs)) + ")" }
    }
    Fetch(src) => { return "ei_fetch(" + cstr(src) + ")" }
    Extract(ty, e, conf) => {
      if includes(cx.payload_types, ty) {
        return "ei_extract_typed(" + gen_expr(e, cx) + ", &" + ty + "_type)"
      } else {
        return "ei_extract(" + gen_expr(e, cx) + ", " + ty + "_domain, (int)(sizeof(" + ty + "_domain)/sizeof(*" + ty + "_domain)))"
      }
    }
    _ => { return "ei_unit() /* expr Phase 2 */" }
  }
}

# The uniform ABI: every fn is `Value f_name(const Value *argv)`, so an argument
# list is passed as a compound array (or 0 for none).
fn call_args(ar, cx) {
  if len(ar) == 0 { return "0" }
  else { return "(const Value[]){" + gen_arglist(ar, 0, cx) + "}" }
}
# Builtins we have runtime support for. Each maps to `ei_<name>(args...)` with the
# same positional args, so dispatch is uniform.
fn is_builtin_c(nm) {
  return nm == "len" or nm == "append" or nm == "has_key" or nm == "get_or"
      or nm == "keys" or nm == "values" or nm == "substring" or nm == "index_of"
      or nm == "contains" or nm == "starts_with" or nm == "ends_with"
      or nm == "to_upper" or nm == "to_lower" or nm == "trim"
      or nm == "replace" or nm == "split" or nm == "loadSource"
      or nm == "abs" or nm == "min" or nm == "max" or nm == "mod" or nm == "concat"
      or nm == "writeFile" or nm == "listDir" or nm == "makeDir" or nm == "fileExists"
      or nm == "readPath" or nm == "getEnv" or nm == "runCmd"
      or nm == "to_dec" or nm == "to_int"
}
# A non-variant call in expression position: builtin, else a direct user-fn call
# (name is a known function) or an indirect call through a value (a fn-valued var).
fn gen_callexpr(nm, ar, cx) {
  if is_builtin_c(nm) { return "ei_" + nm + "(" + gen_arglist(ar, 0, cx) + ")" }
  else {
    if includes(cx.fns, nm) { return "f_" + nm + "(" + call_args(ar, cx) + ")" }
    else { return "ei_call(v_" + nm + ", " + call_args(ar, cx) + ", " + int_str(len(ar)) + ")" }
  }
}

fn gen_arglist(ar, i, cx) {
  if i >= len(ar) { return "" }
  else {
    if i == 0 { return gen_expr(ar[i], cx) + gen_arglist(ar, i + 1, cx) }
    else { return ", " + gen_expr(ar[i], cx) + gen_arglist(ar, i + 1, cx) }
  }
}
fn gen_call_stmt(nm, ar, cx) {
  # I/O + pure builtins (writeFile, loadSource, ...) dispatch to their real ei_<name>
  # even in statement position -- checked before the trace-effect (sink) path.
  if is_builtin_c(nm) { return "  " + gen_callexpr(nm, ar, cx) + ";\n" }
  else {
    if includes(cx.sinks, nm) {
      if len(ar) == 0 { return "  ei_effect(" + cstr(nm) + ", 0, 0);\n" }
      else {
        return "  { Value _args[] = { " + gen_arglist(ar, 0, cx) + " };\n    ei_effect(" + cstr(nm) + ", " + int_str(len(ar)) + ", _args); }\n"
      }
    } else {
      if is_variant(nm) { return "  /* enum ctor stmt */\n" }
      else { return "  " + gen_callexpr(nm, ar, cx) + ";\n" }   # user-fn call (direct or indirect) as a statement
    }
  }
}

# --- statements ---------------------------------------------------------------
fn gen_stmts(ss, i, acc, cx) {
  if i >= len(ss) { return acc }
  else { return gen_stmts(ss, i + 1, acc + gen_stmt(ss[i], cx), cx) }
}
## Generate the C statement(s) for an AST statement node: `let`/assignment, effect
## and function calls, `return`, `if`/`while`, `match` (lowered to tag dispatch), and
## the trust blocks (transparent to codegen; enforced by the checker).
## @param nd — a statement `Node`
## @param cx — codegen context `{sinks, fns}`
## @returns — the C statement string
## @pure
fn gen_stmt(nd, cx) {
  match nd {
    Let(nm, e) => { return "  Value v_" + nm + " = " + gen_expr(e, cx) + ";\n" }
    Asgn(nm, e) => { return "  v_" + nm + " = " + gen_expr(e, cx) + ";\n" }
    Call(nm, ar) => { return gen_call_stmt(nm, ar, cx) }
    Ret(e) => { return "  return " + gen_expr(e, cx) + ";\n" }
    If(c, tb, eb) => {
      return "  if (ei_truthy(" + gen_expr(c, cx) + ")) {\n" + gen_stmts(tb, 0, "", cx) + "  } else {\n" + gen_stmts(eb, 0, "", cx) + "  }\n"
    }
    While(c, wb) => {
      return "  while (ei_truthy(" + gen_expr(c, cx) + ")) {\n" + gen_stmts(wb, 0, "", cx) + "  }\n"
    }
    Match(scrut, arms) => { return gen_match(scrut, arms, cx) }
    Quar(bd) => { return gen_stmts(bd, 0, "", cx) }
    Priv(bd) => { return gen_stmts(bd, 0, "", cx) }
    Commit(bd) => { return gen_stmts(bd, 0, "", cx) }
    Using(caps, bd) => { return gen_stmts(bd, 0, "", cx) }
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
fn gen_arm(arm, i, cx) {
  if arm.pname == "_" {
    if i == 0 { return "  if (1) {\n" + gen_stmts(arm.body, 0, "", cx) + "  }\n" }
    else { return "  else {\n" + gen_stmts(arm.body, 0, "", cx) + "  }\n" }
  } else {
    if i == 0 {
      return "  if (strcmp(ei_enum_tag(_m), " + cstr(arm.pname) + ") == 0) {\n" + gen_binds(arm.binds, 0) + gen_stmts(arm.body, 0, "", cx) + "  }\n"
    } else {
      return "  else if (strcmp(ei_enum_tag(_m), " + cstr(arm.pname) + ") == 0) {\n" + gen_binds(arm.binds, 0) + gen_stmts(arm.body, 0, "", cx) + "  }\n"
    }
  }
}
fn gen_arms(arms, i, cx) {
  if i >= len(arms) { return "" }
  else { return gen_arm(arms[i], i, cx) + gen_arms(arms, i + 1, cx) }
}
fn gen_match(scrut, arms, cx) {
  return "  { Value _m = " + gen_expr(scrut, cx) + ";\n" + gen_arms(arms, 0, cx) + "  }\n"
}

# --- functions (uniform ABI: Value f_name(const Value *argv)) ------------------
fn collect_fns(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { return collect_fns(ss, i + 1, append(acc, fname)) }
      _ => { return collect_fns(ss, i + 1, acc) }
    }
  }
}
fn unpack_params(ps, i) {
  if i >= len(ps) { return "" }
  else { return "  Value v_" + ps[i] + " = argv[" + int_str(i) + "];\n" + unpack_params(ps, i + 1) }
}
fn gen_protos(ss, i, acc) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => { return gen_protos(ss, i + 1, acc + "Value f_" + fname + "(const Value *argv);\n") }
      _ => { return gen_protos(ss, i + 1, acc) }
    }
  }
}
fn gen_fndefs(ss, i, acc, cx) {
  if i >= len(ss) { return acc }
  else {
    match ss[i] {
      FnDef(fname, ps, body) => {
        return gen_fndefs(ss, i + 1, acc + "Value f_" + fname + "(const Value *argv) {\n  (void)argv;\n" + unpack_params(ps, 0) + gen_stmts(body, 0, "", cx) + "  return ei_unit();\n}\n", cx)
      }
      _ => { return gen_fndefs(ss, i + 1, acc, cx) }
    }
  }
}

# --- program ------------------------------------------------------------------
## Emit the full C translation of a resolved statement list: the runtime include,
## closed-type domain arrays, function prototypes + definitions, and a `main` that
## runs the top-level body on a large-stack thread.
## @param ss — the (import-merged) top-level statements
## @returns — the C source string
## @pure
fn emit_program(ss) {
  let cx = {sinks: collect_sinks(ss, 0, []), fns: collect_fns(ss, 0, []), payload_types: payload_roots(ss, 0, [])}
  let dset = desc_set(ss, 0, [])
  let fwds = emit_fwds(dset, 0)
  let doms = emit_domains(ss, 0, "")
  let descs = emit_descs(ss, dset, 0)
  let protos = gen_protos(ss, 0, "")
  let fns = gen_fndefs(ss, 0, "", cx)
  let body = gen_stmts(ss, 0, "", cx)
  return "#include \"ondos_rt.h\"\n" + fwds + doms + descs + protos + fns
       + "static void _ei_top(void) {\n" + body + "}\n"
       + "int main(void) {\n  ei_trace_start();\n  ei_run_big_stack(_ei_top);\n  ei_trace_end();\n  return 0;\n}\n"
}
# --- module resolution (mirrors codegen.os's compile_resolved) ----------------
# Transitively load each `import`ed module's source via loadSource, dedup by name,
# and flat-merge all module definitions ahead of the main program's statements.
type IRc = IRc(loaded, defs)
fn prog_stmts_c(tree) {
  match tree { Prog(ss) => { return ss } _ => { return [tree] } }
}
fn collect_imports_c(stmts, i, loaded, defs) {
  if i >= len(stmts) { return IRc(loaded, defs) }
  else {
    match stmts[i] {
      Import(m) => {
        if includes(loaded, m) { return collect_imports_c(stmts, i + 1, loaded, defs) }
        else {
          let modstmts = prog_stmts_c(parse_program(lex(loadSource(m))))
          match collect_imports_c(modstmts, 0, append(loaded, m), defs) {
            IRc(loaded2, defs2) => {
              return collect_imports_c(stmts, i + 1, loaded2, concat(defs2, modstmts))
            }
          }
        }
      }
      _ => { return collect_imports_c(stmts, i + 1, loaded, defs) }
    }
  }
}
fn resolve_all_c(mainsrc) {
  let mainstmts = prog_stmts_c(parse_program(lex(mainsrc)))
  match collect_imports_c(mainstmts, 0, [], []) {
    IRc(loaded, defs) => { return concat(defs, mainstmts) }
  }
}
## Compile Ondos source to a complete C program: resolve `import`s, then emit.
## The top-level entry of the C back-end.
## @param src — the program source (with its imports resolvable via loadSource)
## @returns — the generated C, as a string
## @pure
fn compile_c(src) { return emit_program(resolve_all_c(src)) }
