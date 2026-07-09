#! The Ondos linter: reports code-cleanliness issues (NOT safety — that is `check`).
#! Reads a program via `loadSource`, scans for the `else if` footgun at the token
#! level (before parsing, which would otherwise hang), then walks the AST for
#! unused bindings, unused parameters, and unreachable code after `return`.
#! @requires loadSource — reads the input program
#! @effect io — emits the diagnostic report
#! @taint flows loadSource

# lint.os — a native, self-hosted linter. Compiled to `ondos-lint` via ondosc.
# It reuses the trusted front-end (`ondos_ast`): a linter-local, line-tracking
# lexer produces {kind, value, line} tokens that `parse_program` consumes unchanged
# (it only reads .kind/.value), so the pristine parser stays untouched while the
# token scan still gets line numbers.
import ondos_ast

# --- line-tracking lexer (mirrors ondos_ast.lex, adding a `line` field) --------
## Tokenize with line numbers: {kind, value, line}. Comments are skipped (like the
## trusted lexer) but each token records the 1-based line it began on.
## @param s — the source text
## @returns — the token list
## @pure
## @taint flows s
fn lex_lines(s) { return ll(s, 0, 1, []) }

fn ll(s, i, line, toks) {
  if i == len(s) {
    return toks
  } else {
    let c = char_at(s, i)
    if c == "\n" {
      return ll(s, i + 1, line + 1, toks)
    } else {
      if is_space(c) {
        return ll(s, i + 1, line, toks)
      } else {
        if c == "#" {
          return ll(s, scan_while(s, i, is_not_newline), line, toks)
        } else {
          if c == "\"" {
            match scan_string(s, i + 1, "") {
              PR(str, e) => { return ll(s, e, line, append(toks, { kind : "STR", value : str, line : line })) }
            }
          } else {
            if is_alpha(c) {
              let e = scan_while(s, i, is_alnum)
              return ll(s, e, line, append(toks, { kind : "IDENT", value : substring(s, i, e), line : line }))
            } else {
              if is_digit(c) {
                let e = scan_while(s, i, is_digit)
                return ll(s, e, line, append(toks, { kind : "INT", value : substring(s, i, e), line : line }))
              } else {
                let c2 = char_at(s, i + 1)
                if ((c == "=" or c == "<" or c == ">" or c == "!") and c2 == "=") or (c == "=" and c2 == ">") { return ll(s, i + 2, line, append(toks, { kind : "PUNCT", value : c + c2, line : line })) } else { return ll(s, i + 1, line, append(toks, { kind : "PUNCT", value : c, line : line })) }
              }
            }
          }
        }
      }
    }
  }
}

# --- token pass: the `else if` footgun ----------------------------------------
# Ondos has no `else if`: it desyncs the recursive-descent parser into an
# exponential backtrack, so we catch it BEFORE parsing (and report the line).
fn scan_else_if(toks, i, acc) {
  if i + 1 >= len(toks) {
    return acc
  } else {
    if toks[i].value == "else" and toks[i + 1].value == "if" {
      let msg = "L" + int_to_str(toks[i + 1].line) + ": else-if is not supported — write `else { if ... }`"
      return scan_else_if(toks, i + 1, append(acc, msg))
    } else {
      return scan_else_if(toks, i + 1, acc)
    }
  }
}

# --- AST pass: referenced variable names --------------------------------------
# Every VarRef name anywhere in a subtree. Conservative: call names and assignment
# targets count as uses too, so a binding is flagged unused only when it appears in
# ZERO references — no false positives.
fn refs(nd) {
  match nd {
    VarRef(nm) => { return [nm] }
    Asgn(nm, e) => { return append(refs(e), nm) }
    Call(nm, ar) => { return append(refs_list(ar), nm) }
    Let(nm, e) => { return refs(e) }
    Ret(e) => { return refs(e) }
    Extract(ty, e, conf) => { return refs(e) }
    Bin(op, l, r) => { return concat(refs(l), refs(r)) }
    If(c, tb, eb) => { return concat(refs(c), concat(refs_list(tb), refs_list(eb))) }
    While(c, wb) => { return concat(refs(c), refs_list(wb)) }
    Prog(ss) => { return refs_list(ss) }
    Quar(bd) => { return refs_list(bd) }
    Priv(bd) => { return refs_list(bd) }
    Commit(bd) => { return refs_list(bd) }
    Using(caps, bd) => { return refs_list(bd) }
    FnDef(fname, ps, body) => { return refs_list(body) }
    RecLit(fnames, fvals) => { return refs_list(fvals) }
    FieldAcc(rec, fname) => { return refs(rec) }
    MapLit(kexprs, vexprs) => { return concat(refs_list(kexprs), refs_list(vexprs)) }
    IndexAcc(cont, idx) => { return concat(refs(cont), refs(idx)) }
    ListLit(elems) => { return refs_list(elems) }
    Match(scrut, arms) => { return concat(refs(scrut), arm_refs(arms, 0)) }
    _ => { return [] }
  }
}

fn refs_list(xs) { return refs_list_go(xs, 0, []) }

fn refs_list_go(xs, i, acc) {
  if i >= len(xs) { return acc } else { return refs_list_go(xs, i + 1, concat(acc, refs(xs[i]))) }
}

fn arm_refs(arms, i) {
  if i >= len(arms) { return [] } else { return concat(refs_list(arms[i].body), arm_refs(arms, i + 1)) }
}

# --- AST pass: names BOUND by `let` (through blocks, not into nested fns) ------
fn nested_lets(ss) { return nlets(ss, 0, []) }

fn nlets(ss, i, acc) {
  if i >= len(ss) { return acc } else { return nlets(ss, i + 1, concat(acc, lets_in(ss[i]))) }
}

fn lets_in(nd) {
  match nd {
    Let(nm, e) => { return [nm] }
    If(c, tb, eb) => { return concat(nested_lets(tb), nested_lets(eb)) }
    While(c, wb) => { return nested_lets(wb) }
    Quar(bd) => { return nested_lets(bd) }
    Priv(bd) => { return nested_lets(bd) }
    Commit(bd) => { return nested_lets(bd) }
    Using(caps, bd) => { return nested_lets(bd) }
    Match(scrut, arms) => { return match_lets(arms, 0) }
    _ => { return [] }
  }
}

fn match_lets(arms, i) {
  if i >= len(arms) { return [] } else { return concat(nested_lets(arms[i].body), match_lets(arms, i + 1)) }
}

# `let`s bound directly at a scope's top level (for the top-level program scope).
fn direct_lets(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      Let(nm, e) => { return direct_lets(ss, i + 1, append(acc, nm)) }
      _ => { return direct_lets(ss, i + 1, acc) }
    }
  }
}

# --- AST pass: unreachable code after `return` --------------------------------
fn has_unreachable(ss) {
  if ret_before_last(ss, 0) { return true } else { return any_block_unreach(ss, 0) }
}

fn ret_before_last(ss, i) {
  if i + 1 >= len(ss) {
    return false
  } else {
    match ss[i] {
      Ret(e) => { return true }
      _ => { return ret_before_last(ss, i + 1) }
    }
  }
}

fn any_block_unreach(ss, i) {
  if i >= len(ss) {
    return false
  } else {
    if block_unreach(ss[i]) { return true } else { return any_block_unreach(ss, i + 1) }
  }
}

fn block_unreach(nd) {
  match nd {
    If(c, tb, eb) => {
      if has_unreachable(tb) { return true } else { return has_unreachable(eb) }
    }
    While(c, wb) => { return has_unreachable(wb) }
    Quar(bd) => { return has_unreachable(bd) }
    Priv(bd) => { return has_unreachable(bd) }
    Commit(bd) => { return has_unreachable(bd) }
    Using(caps, bd) => { return has_unreachable(bd) }
    FnDef(fname, ps, body) => { return has_unreachable(body) }
    Match(scrut, arms) => { return match_unreach(arms, 0) }
    _ => { return false }
  }
}

fn match_unreach(arms, i) {
  if i >= len(arms) {
    return false
  } else {
    if has_unreachable(arms[i].body) { return true } else { return match_unreach(arms, i + 1) }
  }
}

# --- diagnostics --------------------------------------------------------------
# Report each name in `names` that never appears in `used`.
fn unused_diags(ctx, kind, names, used, i, acc) {
  if i >= len(names) {
    return acc
  } else {
    if includes(used, names[i]) {
      return unused_diags(ctx, kind, names, used, i + 1, acc)
    } else {
      let m = ctx + ": unused " + kind + " `" + names[i] + "`"
      return unused_diags(ctx, kind, names, used, i + 1, append(acc, m))
    }
  }
}

fn lint_fn(name, ps, body) {
  let ctx = "fn " + name
  let used = refs_list(body)
  let d1 = unused_diags(ctx, "parameter", ps, used, 0, [])
  let d2 = unused_diags(ctx, "binding", nested_lets(body), used, 0, d1)
  if has_unreachable(body) { return append(d2, ctx + ": unreachable code after `return`") } else { return d2 }
}

fn lint_fns(ss, i, acc) {
  if i >= len(ss) {
    return acc
  } else {
    match ss[i] {
      FnDef(name, ps, body) => { return lint_fns(ss, i + 1, concat(acc, lint_fn(name, ps, body))) }
      _ => { return lint_fns(ss, i + 1, acc) }
    }
  }
}

## Lint a parsed program: unused fn parameters + bindings, unreachable code, and
## unused top-level bindings. Returns a list of diagnostic strings (empty = clean).
## @param prog — the `Prog` AST
## @returns — the diagnostics
## @pure
fn lint_program(prog) {
  match prog {
    Prog(ss) => {
      let fndiags = lint_fns(ss, 0, [])
      let topdiags = unused_diags("top level", "binding", direct_lets(ss, 0, []), refs_list(ss), 0, [])
      return concat(fndiags, topdiags)
    }
    _ => { return [] }
  }
}

# --- doc consistency (line-based, mirrors ondoc's ## block / signature pairing) ---
# Fires ONLY when a `##` doc block immediately precedes a `fn` — it never requires
# docs to exist. It checks that the docs that ARE written agree with the code.
fn dfirst_word(s) {
  let sp = index_of(s, " ")
  if sp >= 0 { return substring(s, 0, sp) } else { return s }
}
fn dstrip_marker(line) {
  let t = trim(line)
  let rest = substring(t, 2, len(t))
  if len(rest) > 0 {
    if substring(rest, 0, 1) == " " { return substring(rest, 1, len(rest)) } else { return rest }
  } else {
    return ""
  }
}
fn dsig_line(t) {
  let cut = index_of(t, "{")
  if cut >= 0 { return trim(substring(t, 0, cut)) } else { return t }
}
fn dfn_name(sig) {
  let op = index_of(sig, "(")
  if op >= 0 { return trim(substring(sig, 3, op)) } else { return trim(substring(sig, 3, len(sig))) }
}
# NOTE: locals must not be named after a builtin (`last`, `first`, `keys`, …) — the
# codegen resolves the builtin ahead of a same-named local, so `len(last)` would run
# on the builtin function. Hence `seg` here.
fn dsplit_commas(s, i, cur, acc) {
  if i >= len(s) {
    let seg = trim(cur)
    if len(seg) > 0 { return append(acc, seg) } else { return acc }
  } else {
    let ch = substring(s, i, i + 1)
    if ch == "," {
      let seg2 = trim(cur)
      if len(seg2) > 0 { return dsplit_commas(s, i + 1, "", append(acc, seg2)) } else { return dsplit_commas(s, i + 1, "", acc) }
    } else {
      return dsplit_commas(s, i + 1, cur + ch, acc)
    }
  }
}
# Find the first ")" — via a char scan, NOT index_of(sig, ")"): passing the string
# literal ")" as a call argument breaks the parser (it mistakes the STR token for
# the closing paren). A comparison against ")" is fine, so this scan is safe.
fn dfind_close(s, i) {
  if i >= len(s) { return 0 - 1 } else { if substring(s, i, i + 1) == ")" { return i } else { return dfind_close(s, i + 1) } }
}
fn dsig_params(sig) {
  let op = index_of(sig, "(")
  let cp = dfind_close(sig, 0)
  if op >= 0 and cp > op { return dsplit_commas(substring(sig, op + 1, cp), 0, "", []) } else { return [] }
}
fn dparam_of(docline) {
  return dfirst_word(trim(substring(docline, 6, len(docline))))
}
fn dcollect_params(pending, i, acc) {
  if i >= len(pending) {
    return acc
  } else {
    if starts_with(pending[i], "@param ") { return dcollect_params(pending, i + 1, append(acc, dparam_of(pending[i]))) } else { return dcollect_params(pending, i + 1, acc) }
  }
}
fn dhas_tag(pending, i, tag) {
  if i >= len(pending) { return false } else { if starts_with(pending[i], tag) { return true } else { return dhas_tag(pending, i + 1, tag) } }
}
fn dmsg(lineno, nm, msg) { return "L" + int_to_str(lineno) + ": fn " + nm + " — " + msg }
fn dunknown(nm, lineno, dparams, params, i, acc) {
  if i >= len(dparams) {
    return acc
  } else {
    if includes(params, dparams[i]) { return dunknown(nm, lineno, dparams, params, i + 1, acc) } else { return dunknown(nm, lineno, dparams, params, i + 1, append(acc, dmsg(lineno, nm, "@param `" + dparams[i] + "` is not a parameter"))) }
  }
}
fn dundoc(nm, lineno, params, dparams, i, acc) {
  if starts_with(nm, "_") {
    return acc
  } else {
  if len(dparams) == 0 {
    return acc
  } else {
    if i >= len(params) {
      return acc
    } else {
      if includes(dparams, params[i]) { return dundoc(nm, lineno, params, dparams, i + 1, acc) } else { return dundoc(nm, lineno, params, dparams, i + 1, append(acc, dmsg(lineno, nm, "parameter `" + params[i] + "` is undocumented (others are)"))) }
    }
  }
  }
}
fn dseen_before(xs, x, i) {
  if i <= 0 { return false } else { if xs[i - 1] == x { return true } else { return dseen_before(xs, x, i - 1) } }
}
fn ddup(nm, lineno, dparams, i, acc) {
  if i >= len(dparams) {
    return acc
  } else {
    if dseen_before(dparams, dparams[i], i) { return ddup(nm, lineno, dparams, i + 1, append(acc, dmsg(lineno, nm, "duplicate @param `" + dparams[i] + "`"))) } else { return ddup(nm, lineno, dparams, i + 1, acc) }
  }
}
fn dcontra(nm, lineno, pending) {
  if dhas_tag(pending, 0, "@pure") and (dhas_tag(pending, 0, "@effect") or dhas_tag(pending, 0, "@requires")) { return [dmsg(lineno, nm, "@pure contradicts @effect/@requires")] } else { return [] }
}
fn dfilter_in(xs, ys, i, acc) {
  if i >= len(xs) {
    return acc
  } else {
    if includes(ys, xs[i]) { return dfilter_in(xs, ys, i + 1, append(acc, xs[i])) } else { return dfilter_in(xs, ys, i + 1, acc) }
  }
}
fn dlist_eq(a, b, i) {
  if i >= len(a) {
    return i >= len(b)
  } else {
    if i >= len(b) { return false } else { if a[i] == b[i] { return dlist_eq(a, b, i + 1) } else { return false } }
  }
}
fn dorder(nm, lineno, params, dparams) {
  if dlist_eq(dfilter_in(params, dparams, 0, []), dfilter_in(dparams, params, 0, []), 0) { return [] } else { return [dmsg(lineno, nm, "@param order differs from the signature")] }
}
fn dcheck_fn(sig, pending, lineno) {
  if len(pending) == 0 {
    return []
  } else {
    let nm = dfn_name(sig)
    let params = dsig_params(sig)
    let dparams = dcollect_params(pending, 0, [])
    let base = concat(concat(concat(dunknown(nm, lineno, dparams, params, 0, []), dundoc(nm, lineno, params, dparams, 0, [])), ddup(nm, lineno, dparams, 0, [])), dcontra(nm, lineno, pending))
    if len(base) == 0 { return dorder(nm, lineno, params, dparams) } else { return base }
  }
}
fn dwalk(lines, i, pending, acc) {
  if i >= len(lines) {
    return acc
  } else {
    let t = trim(lines[i])
    if starts_with(t, "##") {
      return dwalk(lines, i + 1, append(pending, dstrip_marker(lines[i])), acc)
    } else {
      if starts_with(t, "#!") {
        return dwalk(lines, i + 1, pending, acc)
      } else {
        if starts_with(t, "fn ") { return dwalk(lines, i + 1, [], concat(acc, dcheck_fn(dsig_line(t), pending, i + 1))) } else { return dwalk(lines, i + 1, [], acc) }
      }
    }
  }
}
fn doc_check(src) { return dwalk(split(src, "\n"), 0, [], []) }

# --- driver -------------------------------------------------------------------
grant loadSource trusted
grant emit

let src = loadSource("input.os")
let toks = lex_lines(src)
let eif = scan_else_if(toks, 0, [])
let docd = doc_check(src)
privileged {
  if len(eif) > 0 { emit(join(concat(eif, docd), "\n")) } else { emit(join(concat(docd, lint_program(parse_program(toks))), "\n")) }
}
