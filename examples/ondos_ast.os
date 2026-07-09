#! The self-hosted Ondos front-end: lexer, parser, and AST. Defines the `Node`
#! ADT (every syntactic form) and a recursive-descent parser threading token
#! positions functionally. Imported by the checker and the code generators.
#! @pure

# A PARSER FOR ONDOS, WRITTEN IN ONDOS — the front-end of the self-hosted
# toolchain. Source text -> tokens (lexer) -> a real recursive-descent AST from
# recursive algebraic data types. A *module* (definitions only): the parser.os /
# checker2.os / compiler.os drivers import it.
#
# Coverage: the injection-safety core PLUS functions and control flow — fn defs +
# return, if/else, while, assignment, calls, and binary operators (arithmetic +
# comparison) with precedence. String literals are omitted on purpose (the lexer
# stays IDENT/INT/PUNCT); the programs we self-compile thread variables and ints.
import lists
import strings

# --- lexer (chars -> {kind, value} tokens) ------------------------------
fn char_at(s, i) { return substring(s, i, i + 1) }
fn is_digit(c) { return c >= "0" and c <= "9" }
fn is_alpha(c) {
  return (c >= "a" and c <= "z") or (c >= "A" and c <= "Z") or c == "_"
}
fn is_alnum(c) { return is_alpha(c) or is_digit(c) }
fn is_space(c) { return c == " " or c == "\n" or c == "\t" }
fn is_not_newline(c) { return c != "\n" }

fn scan_while(s, i, pred) {
  if i == len(s) { return i }
  else {
    if pred(char_at(s, i)) { return scan_while(s, i + 1, pred) }
    else { return i }
  }
}

## Tokenize source text into a list of `{kind, value}` tokens.
## @param s — the source string
## @returns — the token list (kinds: IDENT, INT, STR, PUNCT)
## @pure
## @taint flows s
fn lex_count_nl(s, i, e, n) {
  if i >= e { return n } else { if char_at(s, i) == "\n" { return lex_count_nl(s, i + 1, e, n + 1) } else { return lex_count_nl(s, i + 1, e, n) } }
}
fn lex(s) { return lex_loop(s, 0, [], 1) }
fn lex_loop(s, i, toks, ln) {
  if i == len(s) { return toks }
  else {
    let c = char_at(s, i)
    if c == "\n" { return lex_loop(s, i + 1, toks, ln + 1) }
    else {
    if is_space(c) { return lex_loop(s, i + 1, toks, ln) }
    else {
    if c == "#" {
      # line comment: skip to the newline (or EOF). Without this the comment body
      # leaks into the token stream — and a stray `{`/`[`/`(` in a comment opens a
      # construct the parser never closes, spinning to EOF.
      return lex_loop(s, scan_while(s, i, is_not_newline), toks, ln)
    } else {
    if c == "\"" {
      match scan_string(s, i + 1, "") {
        PR(str, e) => { return lex_loop(s, e, append(toks, {kind: "STR", value: str, line: ln}), lex_count_nl(s, i, e, ln)) }
      }
    } else {
      if is_alpha(c) {
        let e = scan_while(s, i, is_alnum)
        return lex_loop(s, e, append(toks, {kind: "IDENT", value: substring(s, i, e), line: ln}), ln)
      } else {
        if is_digit(c) {
          let e = scan_while(s, i, is_digit)
          if e + 1 < len(s) and char_at(s, e) == "." and is_digit(char_at(s, e + 1)) {
            let e2 = scan_while(s, e + 1, is_digit)
            return lex_loop(s, e2, append(toks, {kind: "DEC", value: substring(s, i, e2), line: ln}), ln)
          } else {
            return lex_loop(s, e, append(toks, {kind: "INT", value: substring(s, i, e), line: ln}), ln)
          }
        } else {
          # punctuation; merge two-char operators == <= >= != and the => arrow
          let c2 = char_at(s, i + 1)
          if ((c == "=" or c == "<" or c == ">" or c == "!") and c2 == "=")
              or (c == "=" and c2 == ">") {
            return lex_loop(s, i + 2, append(toks, {kind: "PUNCT", value: c + c2, line: ln}), ln)
          } else {
            return lex_loop(s, i + 1, append(toks, {kind: "PUNCT", value: c, line: ln}), ln)
          }
        }
      }
    }
    }
    }
    }
  }
}

# scan a string literal body (i is just past the opening quote); handle escapes.
# The EOF guard is essential: without it an UNTERMINATED string recurses past the end
# of the source forever (it only stopped by faulting on an out-of-bounds read). A
# well-formed string always closes before EOF, so this never changes valid programs.
fn scan_string(s, i, acc) {
  if i >= len(s) { return PR(acc, i) }
  else {
    let c = char_at(s, i)
    if c == "\"" { return PR(acc, i + 1) }
    else {
      if c == "\\" { return scan_string(s, i + 2, acc + unescape(char_at(s, i + 1))) }
      else { return scan_string(s, i + 1, acc + c) }
    }
  }
}
fn unescape(e) {
  if e == "n" { return "\n" }
  else {
    if e == "t" { return "\t" }
    else {
      if e == "\\" { return "\\" }
      else { if e == "\"" { return "\"" } else { return e } }
    }
  }
}

# --- AST (recursive algebraic data types) -------------------------------
## The abstract syntax tree: one variant per syntactic form (statements, expressions,
## the trust blocks, grants, and declarations). Produced by `parse_program`, consumed
## by the checker and the code generators.
type Node =
    Prog(ss)
  | Let(nm, e)
  | Quar(bd)
  | Priv(bd)
  | Commit(bd)              # commit { ... } — privileged-class scope that ALSO
                            # permits irreversible effects (the point of no return)
  | Using(caps, bd)         # using c1, c2 { ... } — attenuate authority to `caps`
                            # (least authority / POLA); a privileged-class scope
  | Fetch(src)
  | Extract(ty, e, conf)    # extract<T>(e) [confidence N] — conf is the floor string
  | Call(nm, ar)
  | VarRef(nm)
  | IntLit(v)
  | DecLit(v)               # decimal literal 10.50 (fixed-point, scale 4)
  | FnDef(fname, ps, body)
  | Ret(e)
  | If(c, tb, eb)
  | While(c, wb)
  | Asgn(nm, e)
  | Bin(op, l, r)
  | RecLit(fnames, fvals)   # record literal: parallel field-name / value lists
  | FieldAcc(rec, fname)    # r.field
  | MapLit(kexprs, vexprs)  # map{ k: v, ... }: parallel key / value expr lists
  | IndexAcc(cont, idx)     # c[i]  (list or map)
  | ListLit(elems)          # [ e1, e2, ... ]
  | TypeDecl(tname, vnames, ptypes)  # type T = V1(a,b) | V2 | ...; ptypes[i] = payload type names of variant i
  | Match(scrut, arms)      # match scrut { Pat(b) => {..} ... }; arm = {pname,binds,body}
  | Import(mname)           # import module
  | Grant(names, mods)      # grant N1 mods1, N2 mods2, ... — parallel lists:
                            # `names` = capability names, `mods` = each one's
                            # modifier-token list (e.g. ["cost","5","irreversible"],
                            # ["trusted"], [":kind","net"]). Captures the full
                            # cost / kind / reversibility / confidence / trusted-
                            # input semantics for the consequence-axis checkers.
  | StrLit(sv)              # "string literal"
  | BoolLit(bv)             # true / false  (bv is the string "true" or "false")
  | Budget(n)               # budget N  (top-level cost budget; n is the int string)
  | Allow(kinds)            # allow k1, k2  (top-level effect-kind allow policy)

## A parse result: a produced node `nd` and the next token position `ps`. Every
## parser function returns one, threading the position functionally.
type PR = PR(nd, ps)

# --- bounds-safe token accessors ----------------------------------------
fn tok_kind(toks, i) { if i >= len(toks) { return "EOF" } else { return toks[i].kind } }
fn tok_val(toks, i) { if i >= len(toks) { return "" } else { return toks[i].value } }
fn tok_line(toks, i) { if i >= len(toks) { return 0 } else { return toks[i].line } }

# --- parser: statements -------------------------------------------------
## Parse a token list into the program AST (a `Prog(statements)` node).
## @param toks — the tokens from `lex`
## @returns — a `Prog` `Node`
## @pure
## @taint flows toks
fn parse_program(toks) {
  match parse_seq(toks, 0, []) { PR(ss, ps) => { return Prog(ss) } }
}

fn parse_seq(toks, i, acc) {
  if i >= len(toks) { return PR(acc, i) }
  else {
    if tok_val(toks, i) == "}" { return PR(acc, i) }
    else {
      match parse_stmt(toks, i) {
        # Progress guard: if a statement consumed no tokens (only possible on malformed
        # input), force-advance so parse_seq can never spin forever. Valid programs
        # always advance, so this is a no-op for them.
        PR(nd, ps) => { if ps <= i { return parse_seq(toks, i + 1, append(acc, nd)) } else { return parse_seq(toks, ps, append(acc, nd)) } }
      }
    }
  }
}

fn parse_stmt(toks, i) {
  let k = tok_val(toks, i)
  if k == "let" { return parse_let(toks, i) }
  else { if k == "import" { return parse_import(toks, i) }
  else { if k == "grant" { return parse_grant(toks, i) }
  else { if k == "budget" { return PR(Budget(tok_val(toks, i + 1)), i + 2) }
  else { if k == "allow" { return parse_allow(toks, i + 1, []) }
  else { if k == "fn" { return parse_fn(toks, i) }
  else { if k == "return" { return parse_return(toks, i) }
  else { if k == "if" { return parse_if(toks, i) }
  else { if k == "while" { return parse_while(toks, i) }
  else { if k == "type" { return parse_type(toks, i) }
  else { if k == "match" { return parse_match(toks, i) }
  else { if k == "quarantined" { return parse_block(toks, i, "quar") }
  else { if k == "privileged" { return parse_block(toks, i, "priv") }
  else { if k == "commit" { return parse_block(toks, i, "commit") }
  else { if k == "using" { return parse_using(toks, i + 1, []) }
  else { return parse_stmt_expr(toks, i) }
  } } } } } } } } } } } } } }
}

fn parse_let(toks, i) {
  let name = tok_val(toks, i + 1)
  match parse_expr(toks, i + 3) { PR(e, ps) => { return PR(Let(name, e), ps) } }
}

# `import a.b.c` — a dotted path locating the module file a/b/c.os within each
# search root. Assembled from IDENT tokens joined by `.` and stored as a slash path;
# a bare `import lists` is the zero-separator case (fully backward compatible).
fn parse_import(toks, i) { return parse_import_tail(toks, i + 1, tok_val(toks, i + 1)) }
fn parse_import_tail(toks, i, acc) {
  if tok_val(toks, i + 1) == "." {
    return parse_import_tail(toks, i + 2, acc + "/" + tok_val(toks, i + 2))
  } else {
    return PR(Import(acc), i + 1)
  }
}

fn parse_block(toks, i, kind) {
  match parse_seq(toks, i + 2, []) {
    PR(ss, ps) => {
      if kind == "quar" { return PR(Quar(ss), ps + 1) }
      else { if kind == "commit" { return PR(Commit(ss), ps + 1) }
      else { return PR(Priv(ss), ps + 1) } }
    }
  }
}

fn parse_fn(toks, i) {
  let name = tok_val(toks, i + 1)
  match parse_params(toks, i + 3, []) {
    PR(ps, p) => {
      match parse_seq(toks, p + 1, []) {
        PR(body, p2) => { return PR(FnDef(name, ps, body, tok_line(toks, i)), p2 + 1) }
      }
    }
  }
}

fn parse_params(toks, i, acc) {
  if tok_val(toks, i) == ")" { return PR(acc, i + 1) }
  else {
    if tok_val(toks, i) == "," { return parse_params(toks, i + 1, acc) }
    else { return parse_params(toks, i + 1, append(acc, tok_val(toks, i))) }
  }
}

fn parse_return(toks, i) {
  match parse_expr(toks, i + 1) { PR(e, p) => { return PR(Ret(e), p) } }
}

fn parse_if(toks, i) {
  match parse_expr(toks, i + 1) {
    PR(c, p) => {
      match parse_seq(toks, p + 1, []) {
        PR(tb, p2) => {
          if tok_val(toks, p2 + 1) == "else" {
            match parse_seq(toks, p2 + 3, []) {
              PR(eb, p3) => { return PR(If(c, tb, eb), p3 + 1) }
            }
          } else {
            return PR(If(c, tb, []), p2 + 1)
          }
        }
      }
    }
  }
}

fn parse_while(toks, i) {
  match parse_expr(toks, i + 1) {
    PR(c, p) => {
      match parse_seq(toks, p + 1, []) {
        PR(wb, p2) => { return PR(While(c, wb), p2 + 1) }
      }
    }
  }
}

# `type Name = V1(a, b) | V2 | V3(x)`
fn parse_type(toks, i) {
  return parse_variants(toks, tok_val(toks, i + 1), i + 3, [], [], tok_line(toks, i))
}
fn parse_variants(toks, tname, i, vnames, ptypess, ln) {
  let vname = tok_val(toks, i)
  if tok_val(toks, i + 1) == "(" {
    match count_ptypes(toks, i + 2, []) {
      PR(pl, p) => {
        if tok_val(toks, p) == "|" {
          return parse_variants(toks, tname, p + 1, append(vnames, vname), append(ptypess, pl), ln)
        } else {
          return PR(TypeDecl(tname, append(vnames, vname), append(ptypess, pl), ln), p)
        }
      }
    }
  } else {
    if tok_val(toks, i + 1) == "|" {
      return parse_variants(toks, tname, i + 2, append(vnames, vname), append(ptypess, []), ln)
    } else {
      return PR(TypeDecl(tname, append(vnames, vname), append(ptypess, []), ln), i + 1)
    }
  }
}
# Collect a variant's payload TYPE NAMES (not just a count), so extract can validate
# each payload against its own closed-type domain recursively.
fn count_ptypes(toks, i, acc) {
  if tok_val(toks, i) == ")" { return PR(acc, i + 1) }
  else {
    if tok_val(toks, i) == "," { return count_ptypes(toks, i + 1, acc) }
    else { return count_ptypes(toks, i + 1, append(acc, tok_val(toks, i))) }
  }
}

# `match scrut { Pat(b) => { body } ... }`  (arm = {pname, binds, body})
fn parse_match(toks, i) {
  match parse_expr(toks, i + 1) {
    PR(scrut, p) => {
      match parse_arms(toks, p + 1, []) {
        PR(arms, p2) => { return PR(Match(scrut, arms, tok_line(toks, i)), p2 + 1) }
      }
    }
  }
}
fn parse_arms(toks, i, acc) {
  if tok_val(toks, i) == "}" { return PR(acc, i) }
  else {
    match parse_arm(toks, i) {
      PR(arm, p) => { return parse_arms(toks, p, append(acc, arm)) }
    }
  }
}
fn parse_arm(toks, i) {
  let pname = tok_val(toks, i)
  if tok_val(toks, i + 1) == "(" {
    match parse_binds(toks, i + 2, []) {
      PR(binds, p) => {                    # p: after ')', then '=>', then '{'
        match parse_seq(toks, p + 2, []) {
          PR(body, p2) => { return PR({pname: pname, binds: binds, body: body}, p2 + 1) }
        }
      }
    }
  } else {                                 # i:pname i+1:'=>' i+2:'{'
    match parse_seq(toks, i + 3, []) {
      PR(body, p2) => { return PR({pname: pname, binds: [], body: body}, p2 + 1) }
    }
  }
}
fn parse_binds(toks, i, acc) {
  if tok_val(toks, i) == ")" { return PR(acc, i + 1) }
  else {
    if tok_val(toks, i) == "," { return parse_binds(toks, i + 1, acc) }
    else { return parse_binds(toks, i + 1, append(acc, tok_val(toks, i))) }
  }
}

# `grant NAME [input|trusted|cost N|irreversible|reversible|confidence N|: kind]*`
# (possibly comma-separated entries). We capture the first name and scan past the
# modifiers — the details are metadata the self-hosted codegen doesn't need.
# Parse the (possibly comma-separated) grant entries after `grant`, capturing
# each capability name and its modifier-token list.
# `using c1, c2 { body }` — collect the capability names up to `{`, then the body.
fn parse_using(toks, i, caps) {
  if tok_val(toks, i) == "{" {
    match parse_seq(toks, i + 1, []) { PR(bd, p) => { return PR(Using(caps, bd), p + 1) } }
  } else {
    if tok_val(toks, i) == "," { return parse_using(toks, i + 1, caps) }
    else { return parse_using(toks, i + 1, append(caps, tok_val(toks, i))) }
  }
}
# `allow k1, k2, ...` — the comma-separated list of permitted effect kinds.
fn parse_allow(toks, i, acc) {
  let acc2 = append(acc, tok_val(toks, i))
  if tok_val(toks, i + 1) == "," { return parse_allow(toks, i + 2, acc2) }
  else { return PR(Allow(acc2), i + 1) }
}
fn parse_grant(toks, i) { return parse_grant_entries(toks, i + 1, [], [], tok_line(toks, i)) }
fn parse_grant_entries(toks, i, names, mods, ln) {
  let nm = tok_val(toks, i)
  match scan_mods(toks, i + 1, []) {
    PR(ms, p) => {
      let names2 = append(names, nm)
      let mods2 = append(mods, ms)
      if tok_val(toks, p) == "," { return parse_grant_entries(toks, p + 1, names2, mods2, ln) }
      else { return PR(Grant(names2, mods2, ln), p) }
    }
  }
}
# Scan one entry's modifiers into a flat token list; stop at `,` or the next
# statement. `cost`/`confidence` take an INT value; `:` takes a kind name.
fn scan_mods(toks, i, acc) {
  let v = tok_val(toks, i)
  if v == "input" or v == "trusted" or v == "irreversible" or v == "reversible" {
    return scan_mods(toks, i + 1, append(acc, v))
  } else {
    if v == "cost" or v == "confidence" {
      return scan_mods(toks, i + 2, append(append(acc, v), tok_val(toks, i + 1)))
    } else {
      if v == ":" {
        return scan_mods(toks, i + 2, append(append(acc, ":kind"), tok_val(toks, i + 1)))
      } else { return PR(acc, i) }
    }
  }
}

fn parse_stmt_expr(toks, i) {
  match parse_expr(toks, i) {
    PR(e, p) => {
      if tok_val(toks, p) == "=" {
        match parse_expr(toks, p + 1) {
          PR(rhs, p2) => { return PR(Asgn(var_name(e), rhs), p2) }
        }
      } else { return PR(e, p) }
    }
  }
}

fn var_name(e) {
  match e {
    VarRef(nm) => { return nm }
    Prog(ss) => { return "" }
    Let(nm, x) => { return "" }
    Quar(b) => { return "" }
    Priv(b) => { return "" }
    Commit(b) => { return "" }
    Using(caps, b) => { return "" }
    Fetch(s) => { return "" }
    Extract(t, x, conf) => { return "" }
    Call(nm, ar) => { return "" }
    IntLit(v) => { return "" }
    DecLit(v) => { return "" }
    FnDef(fn2, ps, b) => { return "" }
    Ret(x) => { return "" }
    If(c, tb, eb) => { return "" }
    While(c, wb) => { return "" }
    Asgn(nm, x) => { return "" }
    Bin(op, l, r) => { return "" }
    RecLit(fnames, fvals) => { return "" }
    FieldAcc(rec, fname) => { return "" }
    MapLit(kexprs, vexprs) => { return "" }
    IndexAcc(cont, idx) => { return "" }
    ListLit(elems) => { return "" }
    TypeDecl(tname, vnames, ptypes) => { return "" }
    Match(scrut, arms) => { return "" }
    Import(mname) => { return "" }
    Grant(names, mods) => { return "" }
    StrLit(sv) => { return "" }
    BoolLit(bv) => { return "" }
    Budget(n) => { return "" }
    Allow(kinds) => { return "" }
  }
}

# --- parser: expressions (precedence: compare < add < mul < atom) -------
fn parse_expr(toks, i) { return parse_or(toks, i) }

# Boolean operators: lowest precedence, left-associative, below comparison —
# matching the Python parser (or < and < cmp). `and`/`or` lex as IDENT tokens,
# so we dispatch on tok_val. Without these levels an `and`/`or` in a condition
# left the operator token unconsumed, desyncing the caller (e.g. parse_if, which
# assumes the condition ends exactly at the block's `{`) into an EOF spin.
# `not` is never emitted by our sources, so a unary-not level is omitted.
fn parse_or(toks, i) {
  match parse_and(toks, i) { PR(l, p) => { return parse_or_tail(toks, p, l) } }
}
fn parse_or_tail(toks, i, l) {
  if tok_val(toks, i) == "or" {
    match parse_and(toks, i + 1) { PR(r, p) => { return parse_or_tail(toks, p, Bin("or", l, r, tok_line(toks, i))) } }
  } else { return PR(l, i) }
}
fn parse_and(toks, i) {
  match parse_cmp(toks, i) { PR(l, p) => { return parse_and_tail(toks, p, l) } }
}
fn parse_and_tail(toks, i, l) {
  if tok_val(toks, i) == "and" {
    match parse_cmp(toks, i + 1) { PR(r, p) => { return parse_and_tail(toks, p, Bin("and", l, r, tok_line(toks, i))) } }
  } else { return PR(l, i) }
}

fn is_cmp(op) {
  return op == "==" or op == "!=" or op == "<" or op == ">"
      or op == "<=" or op == ">="
}

fn parse_cmp(toks, i) {
  match parse_add(toks, i) {
    PR(l, p) => {
      if is_cmp(tok_val(toks, p)) {
        match parse_add(toks, p + 1) {
          PR(r, p2) => { return PR(Bin(tok_val(toks, p), l, r, tok_line(toks, p)), p2) }
        }
      } else { return PR(l, p) }
    }
  }
}

fn parse_add(toks, i) {
  match parse_mul(toks, i) { PR(l, p) => { return parse_add_tail(toks, p, l) } }
}
fn parse_add_tail(toks, i, l) {
  let op = tok_val(toks, i)
  if op == "+" or op == "-" {
    match parse_mul(toks, i + 1) {
      PR(r, p) => { return parse_add_tail(toks, p, Bin(op, l, r, tok_line(toks, i))) }
    }
  } else { return PR(l, i) }
}

fn parse_mul(toks, i) {
  match parse_postfix(toks, i) { PR(l, p) => { return parse_mul_tail(toks, p, l) } }
}

# postfix `.field` chains after a primary atom
fn parse_postfix(toks, i) {
  match parse_atom(toks, i) { PR(node, p) => { return parse_postfix_tail(toks, p, node) } }
}
fn parse_postfix_tail(toks, i, node) {
  if tok_val(toks, i) == "." {
    return parse_postfix_tail(toks, i + 2, FieldAcc(node, tok_val(toks, i + 1), tok_line(toks, i)))
  } else {
    if tok_val(toks, i) == "[" {
      match parse_expr(toks, i + 1) {
        PR(idx, p) => { return parse_postfix_tail(toks, p + 1, IndexAcc(node, idx, tok_line(toks, i))) }
      }
    } else { return PR(node, i) }
  }
}
fn parse_mul_tail(toks, i, l) {
  if tok_val(toks, i) == "*" or tok_val(toks, i) == "/" {
    # right operand must also take postfix (.field / [idx]) — parse_postfix, not
    # parse_atom — so `r.x * r.y` parses. `/` is the decimal-division operator
    # (int operands are rejected by the type pass; runtime does banker's rounding).
    let op = tok_val(toks, i)
    match parse_postfix(toks, i + 1) {
      PR(r, p) => { return parse_mul_tail(toks, p, Bin(op, l, r, tok_line(toks, i))) }
    }
  } else { return PR(l, i) }
}

fn parse_atom(toks, i) {
  let k = tok_kind(toks, i)
  let v = tok_val(toks, i)
  # Dispatch STR/INT by token KIND first: a string literal's value can equal a
  # structural token (e.g. "[" , "{" , "(" , "fetch"), and the value-based checks
  # below would otherwise mistake it for that punctuation/keyword and desync.
  if k == "STR" { return PR(StrLit(v), i + 1) }
  else {
  if k == "INT" { return PR(IntLit(v), i + 1) }
  else {
  if v == "true" or v == "false" { return PR(BoolLit(v), i + 1) }
  else {
  if v == "-" {
    # unary minus: desugar `-e` to `0 - e` (matches the Python parser's bytecode).
    match parse_atom(toks, i + 1) { PR(e, p) => { return PR(Bin("-", IntLit("0"), e, tok_line(toks, i)), p) } }
  } else {
  if v == "map" and tok_val(toks, i + 1) == "{" { return parse_map(toks, i) }
  else {
  if v == "[" { return parse_list(toks, i) }
  else {
  if v == "{" { return parse_record(toks, i) }
  else {
  if v == "(" {
    match parse_expr(toks, i + 1) { PR(e, p) => { return PR(e, p + 1) } }
  } else {
    if v == "fetch" { return parse_fetch(toks, i) }
    else {
      if v == "extract" { return parse_extract(toks, i) }
      else {
        if k == "DEC" { return PR(DecLit(v), i + 1) }
        else {
          if k == "STR" { return PR(StrLit(v), i + 1) }
          else {
            if tok_val(toks, i + 1) == "(" { return parse_call(toks, i) }
            else { return PR(VarRef(v), i + 1) }
          }
        }
      }
    }
  }
  }
  }
  }
  }
  }
  }
  }
}

# `[ e1, e2, ... ]`  list literal  (i: '[')
fn parse_list(toks, i) { return parse_list_elems(toks, i + 1, []) }
fn parse_list_elems(toks, i, acc) {
  if tok_val(toks, i) == "]" { return PR(ListLit(acc), i + 1) }
  else {
    if tok_val(toks, i) == "," { return parse_list_elems(toks, i + 1, acc) }
    else {
      match parse_expr(toks, i) {
        PR(e, p) => { return parse_list_elems(toks, p, append(acc, e)) }
      }
    }
  }
}

# `map{ k1: v1, k2: v2 }`  map literal  (i: 'map', i+1: '{')
# (params ks/vs, NOT keys/vals: `keys` is a builtin and the bytecode backend
# resolves a builtin name ahead of a same-named local — a latent toolchain
# inconsistency; sidestep it by not shadowing a builtin.)
fn parse_map(toks, i) { return parse_map_entries(toks, i + 2, [], []) }
fn parse_map_entries(toks, i, ks, vs) {
  if tok_val(toks, i) == "}" { return PR(MapLit(ks, vs), i + 1) }
  else {
    if tok_val(toks, i) == "," { return parse_map_entries(toks, i + 1, ks, vs) }
    else {
      match parse_expr(toks, i) {
        PR(kk, p) => {
          match parse_expr(toks, p + 1) {   # p: ':', p+1: value
            PR(vv, p2) => { return parse_map_entries(toks, p2, append(ks, kk), append(vs, vv)) }
          }
        }
      }
    }
  }
}

# `{ f1: v1, f2: v2 }`  record literal
fn parse_record(toks, i) { return parse_rec_fields(toks, i + 1, [], []) }
fn parse_rec_fields(toks, i, names, vals) {
  if tok_val(toks, i) == "}" { return PR(RecLit(names, vals), i + 1) }
  else {
    if tok_val(toks, i) == "," { return parse_rec_fields(toks, i + 1, names, vals) }
    else {
      let fname = tok_val(toks, i)
      match parse_expr(toks, i + 2) {
        PR(v, p) => { return parse_rec_fields(toks, p, append(names, fname), append(vals, v)) }
      }
    }
  }
}

fn parse_fetch(toks, i) { return PR(Fetch(tok_val(toks, i + 2)), i + 4) }

fn parse_extract(toks, i) {
  let ty = tok_val(toks, i + 2)
  match parse_expr(toks, i + 5) {
    PR(e, ps) => {
      # ps is at the closing ')'. An optional `confidence N` postfix declares the
      # confidence floor of the extracted value (default 100 = certain).
      if tok_val(toks, ps + 1) == "confidence" {
        return PR(Extract(ty, e, tok_val(toks, ps + 2)), ps + 3)
      } else { return PR(Extract(ty, e, "100"), ps + 1) }
    }
  }
}

fn parse_call(toks, i) {
  match parse_args(toks, i + 2, []) {
    PR(ar, ps) => { return PR(Call(tok_val(toks, i), ar, tok_line(toks, i)), ps) }
  }
}

fn parse_args(toks, i, acc) {
  if tok_val(toks, i) == ")" { return PR(acc, i + 1) }
  else {
    match parse_expr(toks, i) {
      PR(e, ps) => {
        if tok_val(toks, ps) == "," { return parse_args(toks, ps + 1, append(acc, e)) }
        else { return parse_args(toks, ps, append(acc, e)) }
      }
    }
  }
}

# --- render (AST -> canonical string, for testing the parser) -----------
## Render an AST `Node` back to a readable string (for debugging / round-trips).
## @param nd — a `Node`
## @returns — its textual form
## @pure
fn render(nd) {
  match nd {
    Prog(ss) => { return "Prog[" + render_list(ss, 0) + "]" }
    Let(nm, e) => { return "Let(" + nm + "," + render(e) + ")" }
    Quar(bd) => { return "Quar[" + render_list(bd, 0) + "]" }
    Priv(bd) => { return "Priv[" + render_list(bd, 0) + "]" }
    Commit(bd) => { return "Commit[" + render_list(bd, 0) + "]" }
    Using(caps, bd) => { return "Using[" + render_list(bd, 0) + "]" }
    Fetch(src) => { return "Fetch(" + src + ")" }
    Extract(ty, e, conf) => { return "Extract(" + ty + "," + render(e) + ")" }
    Call(nm, ar) => { return "Call(" + nm + "," + render_list(ar, 0) + ")" }
    VarRef(nm) => { return "Var(" + nm + ")" }
    IntLit(v) => { return "Int(" + v + ")" }
    DecLit(v) => { return "Dec(" + v + ")" }
    FnDef(fname, ps, body) => {
      return "Fn(" + fname + ",[" + join_strs(ps, 0) + "],[" + render_list(body, 0) + "])"
    }
    Ret(e) => { return "Ret(" + render(e) + ")" }
    If(c, tb, eb) => {
      return "If(" + render(c) + ",[" + render_list(tb, 0) + "],[" + render_list(eb, 0) + "])"
    }
    While(c, wb) => { return "While(" + render(c) + ",[" + render_list(wb, 0) + "])" }
    Asgn(nm, e) => { return "Asgn(" + nm + "," + render(e) + ")" }
    Bin(op, l, r) => { return "Bin(" + op + "," + render(l) + "," + render(r) + ")" }
    RecLit(fnames, fvals) => { return "Rec[" + join_strs(fnames, 0) + "]" }
    FieldAcc(rec, fname) => { return "Field(" + render(rec) + "," + fname + ")" }
    MapLit(kexprs, vexprs) => { return "Map[" + render_list(vexprs, 0) + "]" }
    IndexAcc(cont, idx) => { return "Index(" + render(cont) + "," + render(idx) + ")" }
    ListLit(elems) => { return "List[" + render_list(elems, 0) + "]" }
    TypeDecl(tname, vnames, ptypes) => { return "Type(" + tname + ",[" + join_strs(vnames, 0) + "])" }
    Match(scrut, arms) => { return "Match(" + render(scrut) + "," + int_to_str(len(arms)) + ")" }
    Import(mname) => { return "Import(" + mname + ")" }
    Grant(names, mods) => { return "Grant[" + join_strs(names, 0) + "]" }
    StrLit(sv) => { return "Str(" + sv + ")" }
    BoolLit(bv) => { return "Bool(" + bv + ")" }
    Budget(n) => { return "Budget(" + n + ")" }
    Allow(kinds) => { return "Allow[" + join_strs(kinds, 0) + "]" }
  }
}

fn int_to_str(n) { return "" + n }

fn render_list(xs, i) {
  if i >= len(xs) { return "" }
  else {
    if i == 0 { return render(xs[i]) + render_list(xs, i + 1) }
    else { return "," + render(xs[i]) + render_list(xs, i + 1) }
  }
}

fn join_strs(xs, i) {
  if i >= len(xs) { return "" }
  else {
    if i == 0 { return xs[i] + join_strs(xs, i + 1) }
    else { return "," + xs[i] + join_strs(xs, i + 1) }
  }
}
