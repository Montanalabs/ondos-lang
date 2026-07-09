#! The Ondos formatter: canonical, gofmt-style layout for `.os` source.
#! Reads a program via `loadSource`, reflows it (2-space indent, one statement per
#! line, canonical spacing, brace expansion), and preserves every comment. It is
#! surface-preserving by construction: it re-emits the ORIGINAL tokens with new
#! whitespace, so it can never change meaning. The driver double-checks anyway —
#! it trusted-parses input and output and compares, and compares the comment sets,
#! falling back to the original untouched on any mismatch.
#! @requires loadSource — reads the input program
#! @effect io — emits the formatted source
#! @taint flows loadSource

# fmt.os — a native, self-hosted formatter (compiled to `ondos-fmt` via ondosc).
# It reuses the trusted front-end (`ondos_ast`) as a boundary-finder: `parse_expr`
# and `parse_stmt` give exact token positions, so the recognizer below builds a
# layout tree of token spans + block nesting without reconstructing syntax. The
# printer re-emits the original tokens with canonical spacing.
import ondos_ast

# --- comment-aware lexer: code tokens {kind,value,line} + comments {text,line,own} ---
fn fmt_lex(s) { return fl(s, 0, 1, true, [], []) }

fn fl(s, i, line, atStart, toks, cms) {
  if i == len(s) {
    return { toks : toks, cms : cms }
  } else {
    let c = char_at(s, i)
    if c == "\n" {
      return fl(s, i + 1, line + 1, true, toks, cms)
    } else {
      if c == " " or c == "\t" {
        return fl(s, i + 1, line, atStart, toks, cms)
      } else {
        if c == "#" {
          let e = scan_while(s, i, is_not_newline)
          return fl(s, e, line, atStart, toks, append(cms, { text : rstrip(substring(s, i, e)), line : line, own : atStart }))
        } else {
          if c == "\"" {
            match scan_string(s, i + 1, "") {
              # keep the RAW quoted span (quotes + original escapes) so re-emit is exact;
              # scan_string's unescaped value would drop the quotes and change the token.
              PR(str, e) => { return fl(s, e, line, false, append(toks, { kind : "STR", value : substring(s, i, e), line : line }), cms) }
            }
          } else {
            if is_alpha(c) {
              let e = scan_while(s, i, is_alnum)
              return fl(s, e, line, false, append(toks, { kind : "IDENT", value : substring(s, i, e), line : line }), cms)
            } else {
              if is_digit(c) {
                let e = scan_while(s, i, is_digit)
                return fl(s, e, line, false, append(toks, { kind : "INT", value : substring(s, i, e), line : line }), cms)
              } else {
                let c2 = char_at(s, i + 1)
                if ((c == "=" or c == "<" or c == ">" or c == "!") and c2 == "=") or (c == "=" and c2 == ">") { return fl(s, i + 2, line, false, append(toks, { kind : "PUNCT", value : c + c2, line : line }), cms) } else { return fl(s, i + 1, line, false, append(toks, { kind : "PUNCT", value : c, line : line }), cms) }
              }
            }
          }
        }
      }
    }
  }
}

fn rstrip(s) {
  let n = len(s)
  if n == 0 {
    return s
  } else {
    let last = substring(s, n - 1, n)
    if last == " " or last == "\t" or last == "\n" { return rstrip(substring(s, 0, n - 1)) } else { return s }
  }
}

fn fline(toks, i) {
  if i >= len(toks) {
    return 0
  } else {
    if i < 0 { return 0 } else { return toks[i].line }
  }
}

fn ind(n) { return repeat("  ", n) }

# --- layout tree ---------------------------------------------------------------
# Leaf: inline token span [a,b). The compound forms carry header/body spans and the
# index of their closing brace(s), so the printer can place trailing comments.
type Lay = Leaf(a, b) | Fn(a, b, body, cl) | If(a, b, tb, he, eb, eob, tcl, ecl) | While(a, b, body, cl) | Block(oi, kw, body, cl) | Using(a, b, body, cl) | Match(a, b, arms, cl)

# --- recognizer: tokens -> layout tree (reuses trusted parse_expr/parse_stmt) ---
fn fseq(toks, i, acc) {
  if i >= len(toks) {
    return PR(acc, i)
  } else {
    if tok_val(toks, i) == "}" {
      return PR(acc, i)
    } else {
      let sline = fline(toks, i)
      match fstmt(toks, i) {
        PR(nd, ps) => { return fseq(toks, ps, append(acc, { n : nd, s : sline, e : fline(toks, ps - 1) })) }
      }
    }
  }
}

fn fstmt(toks, i) {
  let k = tok_val(toks, i)
  if k == "fn" {
    return fstmt_fn(toks, i)
  } else {
    if k == "if" {
      return fstmt_if(toks, i)
    } else {
      if k == "while" {
        return fstmt_while(toks, i)
      } else {
        if k == "match" {
          return fstmt_match(toks, i)
        } else {
          if k == "quarantined" {
            return fstmt_block(toks, i, "quarantined")
          } else {
            if k == "privileged" {
              return fstmt_block(toks, i, "privileged")
            } else {
              if k == "commit" {
                return fstmt_block(toks, i, "commit")
              } else {
                if k == "using" { return fstmt_using(toks, i) } else { return fstmt_leaf(toks, i) }
              }
            }
          }
        }
      }
    }
  }
}

fn fstmt_leaf(toks, i) {
  match parse_stmt(toks, i) {
    PR(nd, ps) => { return PR(Leaf(i, ps), ps) }
  }
}

fn scan_to(toks, i, v) {
  if tok_val(toks, i) == v { return i } else { return scan_to(toks, i + 1, v) }
}

fn fstmt_fn(toks, i) {
  let b = scan_to(toks, i, "{")
  match fseq(toks, b + 1, []) {
    PR(body, q) => { return PR(Fn(i, b, body, q), q + 1) }
  }
}

fn fstmt_while(toks, i) {
  match parse_expr(toks, i + 1) {
    PR(c, p) => {
      match fseq(toks, p + 1, []) {
        PR(body, q) => { return PR(While(i, p, body, q), q + 1) }
      }
    }
  }
}

fn fstmt_if(toks, i) {
  match parse_expr(toks, i + 1) {
    PR(c, p) => {
      match fseq(toks, p + 1, []) {
        PR(tb, q) => {
          if tok_val(toks, q + 1) == "else" {
            match fseq(toks, q + 3, []) {
              PR(eb, q2) => { return PR(If(i, p, tb, "1", eb, q + 2, q, q2), q2 + 1) }
            }
          } else {
            return PR(If(i, p, tb, "0", [], q, q, q), q + 1)
          }
        }
      }
    }
  }
}

fn fstmt_block(toks, i, kw) {
  match fseq(toks, i + 2, []) {
    PR(body, q) => { return PR(Block(i, kw, body, q), q + 1) }
  }
}

fn fstmt_using(toks, i) {
  let b = scan_to(toks, i, "{")
  match fseq(toks, b + 1, []) {
    PR(body, q) => { return PR(Using(i, b, body, q), q + 1) }
  }
}

fn fstmt_match(toks, i) {
  match parse_expr(toks, i + 1) {
    PR(sc, p) => {
      match farms(toks, p + 1, []) {
        PR(arms, q) => { return PR(Match(i, p, arms, q), q + 1) }
      }
    }
  }
}

fn farms(toks, i, acc) {
  if tok_val(toks, i) == "}" {
    return PR(acc, i)
  } else {
    let arrow = scan_to(toks, i, "=>")
    match fseq(toks, arrow + 2, []) {
      PR(body, q) => { return farms(toks, q + 1, append(acc, { pa : i, pb : arrow, body : body, cl : q })) }
    }
  }
}

# --- canonical inline spacing: re-emit tokens [a,b) --------------------------------
fn sp(toks, a, b) {
  if a >= b { return "" } else { return tok_val(toks, a) + sp_rest(toks, a, b, a + 1) }
}

fn sp_rest(toks, a, b, i) {
  if i >= b { return "" } else { return sep(toks, a, i) + tok_val(toks, i) + sp_rest(toks, a, b, i + 1) }
}

fn is_kw(v) { return v == "let" or v == "fn" or v == "type" or v == "import" or v == "return" or v == "match" or v == "if" or v == "else" or v == "while" or v == "and" or v == "or" or v == "not" or v == "grant" or v == "budget" or v == "allow" or v == "using" or v == "quarantined" or v == "privileged" or v == "commit" or v == "confidence" or v == "cost" or v == "input" or v == "trusted" or v == "irreversible" or v == "reversible" or v == "true" or v == "false" or v == "fetch" or v == "extract" }

fn is_callable(toks, k) {
  let v = tok_val(toks, k)
  if v == ")" or v == "]" or v == ">" {
    return true
  } else {
    if tok_kind(toks, k) == "IDENT" {
      if is_kw(v) { return false } else { return true }
    } else {
      return false
    }
  }
}

fn is_op(v) { return v == "+" or v == "-" or v == "*" or v == "/" or v == "=" or v == "==" or v == "!=" or v == "<" or v == ">" or v == "<=" or v == ">=" or v == "=>" or v == "and" or v == "or" or v == "not" or v == "(" or v == "[" or v == "," or v == "return" or v == "if" or v == "while" }

fn is_unary(toks, a, k) {
  if k == a { return true } else { return is_op(tok_val(toks, k - 1)) }
}

fn sep(toks, a, i) {
  let p = tok_val(toks, i - 1)
  let c = tok_val(toks, i)
  if c == "," or c == ")" or c == "]" or c == "." {
    return ""
  } else {
    if p == "(" or p == "[" or p == "." {
      return ""
    } else {
      if (c == "(" or c == "[") and is_callable(toks, i - 1) {
        return ""
      } else {
        if c == "(" and p == ">" {
          return ""
        } else {
          if c == "<" and (p == "fetch" or p == "extract") {
            return ""
          } else {
            if p == "<" and (tok_val(toks, i - 2) == "fetch" or tok_val(toks, i - 2) == "extract") {
              return ""
            } else {
              if c == ">" and tok_val(toks, i - 2) == "<" and (tok_val(toks, i - 3) == "fetch" or tok_val(toks, i - 3) == "extract") {
                return ""
              } else {
                if p == "-" and is_unary(toks, a, i - 1) { return "" } else { return " " }
              }
            }
          }
        }
      }
    }
  }
}

# --- comment helpers -----------------------------------------------------------
fn blank_str(prevCl, line) {
  if prevCl > 0 {
    if line - prevCl >= 2 { return "\n" } else { return "" }
  } else {
    return ""
  }
}

fn lead_comments(cms, lo, hi, indent) { return lc(cms, 0, lo, hi, indent, 0) }

fn lc(cms, k, lo, hi, indent, prevCl) {
  if k >= len(cms) {
    return ""
  } else {
    let cm = cms[k]
    if cm.own and cm.line > lo and cm.line < hi { return blank_str(prevCl, cm.line) + ind(indent) + cm.text + "\n" + lc(cms, k + 1, lo, hi, indent, cm.line) } else { return lc(cms, k + 1, lo, hi, indent, prevCl) }
  }
}

fn trail_comment(cms, eline) { return tc(cms, 0, eline) }

fn tc(cms, k, eline) {
  if k >= len(cms) {
    return ""
  } else {
    let cm = cms[k]
    if cm.own {
      return tc(cms, k + 1, eline)
    } else {
      if cm.line == eline { return "  " + cm.text } else { return tc(cms, k + 1, eline) }
    }
  }
}

fn first_block_line(cms, lo, hi) { return fbl(cms, 0, lo, hi, hi) }

fn fbl(cms, k, lo, hi, best) {
  if k >= len(cms) {
    return best
  } else {
    let cm = cms[k]
    if cm.own and cm.line > lo and cm.line < hi and cm.line < best { return fbl(cms, k + 1, lo, hi, cm.line) } else { return fbl(cms, k + 1, lo, hi, best) }
  }
}

fn has_comment_in(cms, lo, hi) { return hci(cms, 0, lo, hi) }

fn hci(cms, k, lo, hi) {
  if k >= len(cms) {
    return false
  } else {
    if cms[k].line >= lo and cms[k].line <= hi { return true } else { return hci(cms, k + 1, lo, hi) }
  }
}

# --- printer -------------------------------------------------------------------
fn is_leaf(n) {
  match n {
    Leaf(a, b) => { return true }
    _ => { return false }
  }
}

fn is_fn(n) {
  match n {
    Fn(a, b, body, cl) => { return true }
    _ => { return false }
  }
}
# The top-level GROUP an item belongs to: functions each stand alone, imports / type
# decls / capability decls (grant|budget|allow) / the executable flow are each a group.
# One blank line separates adjacent groups of different kinds.
fn item_kind(toks, r) {
  match r.n {
    Fn(a, b, body, cl) => { return "fn" }
    Leaf(a, b) => {
      let kw = tok_val(toks, a)
      if kw == "import" { return "import" }
      else {
        if kw == "type" { return "type" }
        else {
          if kw == "grant" or kw == "budget" or kw == "allow" { return "cap" }
          else { return "flow" }
        }
      }
    }
    _ => { return "flow" }
  }
}

fn last_e(body, headLine) {
  if len(body) == 0 { return headLine } else { return body[len(body) - 1].e }
}

# A block inlines to `{ ... }` on one line when it holds exactly one statement that is
# itself inline-friendly (a leaf, or a nested block that inlines — e.g. `using x { commit
# { f(y) } }`) and there is no OWN-LINE comment inside it. A trailing comment after the
# block does not block inlining — it is appended once by the enclosing statement.
fn inlineable(toks, cms, body, headLine) {
  if len(body) == 1 {
    if has_own_comment_in(cms, headLine, body[0].e) { return false } else { return inl_node(toks, cms, body[0].n, headLine) }
  } else {
    return false
  }
}
fn inl_node(toks, cms, n, headLine) {
  match n {
    Leaf(a, b) => { return true }
    Block(oi, kw, bd, cl) => { return inlineable(toks, cms, bd, headLine) }
    Using(a, b, bd, cl) => { return inlineable(toks, cms, bd, headLine) }
    _ => { return false }
  }
}
fn has_own_comment_in(cms, lo, hi) { return hoci(cms, 0, lo, hi) }
fn hoci(cms, k, lo, hi) {
  if k >= len(cms) {
    return false
  } else {
    if cms[k].own and cms[k].line >= lo and cms[k].line <= hi { return true } else { return hoci(cms, k + 1, lo, hi) }
  }
}

fn p_block(toks, cms, body, indent, headLine, closeLine) {
  if inlineable(toks, cms, body, headLine) { return " { " + p_lay(toks, cms, body[0].n, indent) + " }" } else { return " {\n" + p_seq(toks, cms, body, 0, indent + 1, headLine) + lead_comments(cms, last_e(body, headLine), closeLine, indent + 1) + ind(indent) + "}" }
}

fn p_if(toks, cms, a, b, tb, he, eb, eob, tcl, ecl, indent) {
  let hl = fline(toks, a)
  let inlT = inlineable(toks, cms, tb, hl)
  if inlT and elseInl(toks, cms, he, eb, eob) {
    let base = sp(toks, a, b) + " { " + p_lay(toks, cms, tb[0].n, indent) + " }"
    if he == "1" { return base + " else { " + p_lay(toks, cms, eb[0].n, indent) + " }" } else { return base }
  } else {
    let thenp = sp(toks, a, b) + " {\n" + p_seq(toks, cms, tb, 0, indent + 1, hl) + lead_comments(cms, last_e(tb, hl), fline(toks, tcl), indent + 1) + ind(indent) + "}"
    if he == "1" {
      let el = fline(toks, eob)
      return thenp + " else {\n" + p_seq(toks, cms, eb, 0, indent + 1, el) + lead_comments(cms, last_e(eb, el), fline(toks, ecl), indent + 1) + ind(indent) + "}"
    } else {
      return thenp
    }
  }
}

fn elseInl(toks, cms, he, eb, eob) {
  if he == "0" { return true } else { return inlineable(toks, cms, eb, fline(toks, eob)) }
}

fn p_arms(toks, cms, arms, indent, headLine) { return " {\n" + p_arms_seq(toks, cms, arms, 0, indent + 1, headLine) + ind(indent) + "}" }

fn p_arms_seq(toks, cms, arms, k, indent, prevE) {
  if k >= len(arms) {
    return ""
  } else {
    let arm = arms[k]
    let al = fline(toks, arm.pa)
    let armstr = ind(indent) + sp(toks, arm.pa, arm.pb) + " =>" + p_block(toks, cms, arm.body, indent, al, fline(toks, arm.cl))
    return blank_str2(prevE, first_block_line(cms, prevE, al)) + lead_comments(cms, prevE, al, indent) + armstr + "\n" + p_arms_seq(toks, cms, arms, k + 1, indent, fline(toks, arm.cl))
  }
}

fn p_lay(toks, cms, node, indent) {
  match node {
    Leaf(a, b) => { return sp(toks, a, b) }
    Fn(a, b, body, cl) => { return sp(toks, a, b) + p_block(toks, cms, body, indent, fline(toks, a), fline(toks, cl)) }
    While(a, b, body, cl) => { return sp(toks, a, b) + p_block(toks, cms, body, indent, fline(toks, a), fline(toks, cl)) }
    Using(a, b, body, cl) => { return sp(toks, a, b) + p_block(toks, cms, body, indent, fline(toks, a), fline(toks, cl)) }
    Block(oi, kw, body, cl) => { return kw + p_block(toks, cms, body, indent, fline(toks, oi), fline(toks, cl)) }
    If(a, b, tb, he, eb, eob, tcl, ecl) => { return p_if(toks, cms, a, b, tb, he, eb, eob, tcl, ecl, indent) }
    Match(a, b, arms, cl) => { return sp(toks, a, b) + p_arms(toks, cms, arms, indent, fline(toks, a)) }
    _ => { return "" }
  }
}

fn blank_str2(prevE, firstL) {
  if prevE == 0 {
    return ""
  } else {
    if firstL - prevE >= 2 { return "\n" } else { return "" }
  }
}

# Blank-line policy: at the top level, put exactly one blank line between adjacent items
# of DIFFERENT groups (imports | capability decls | type decls | functions | flow) — so
# functions stand alone and imports/types/etc. are visually separated regardless of how
# the source spaced them. Within a group, and below the top level, preserve the source's
# own blank lines (collapsed to at most one).
fn blank_before_item(toks, cms, recs, i, indent, prevE) {
  if indent == 0 and i > 0 {
    if is_fn(recs[i].n) or is_fn(recs[i - 1].n) { return "\n" }
    else {
      if item_kind(toks, recs[i]) == item_kind(toks, recs[i - 1]) { return blank_str2(prevE, first_block_line(cms, prevE, recs[i].s)) }
      else { return "\n" }
    }
  } else { return blank_str2(prevE, first_block_line(cms, prevE, recs[i].s)) }
}

fn p_seq(toks, cms, recs, i, indent, prevE) {
  if i >= len(recs) {
    return ""
  } else {
    let r = recs[i]
    let blank = blank_before_item(toks, cms, recs, i, indent, prevE)
    let line = ind(indent) + p_lay(toks, cms, r.n, indent) + trail_comment(cms, r.e)
    return blank + lead_comments(cms, prevE, r.s, indent) + line + "\n" + p_seq(toks, cms, recs, i + 1, indent, r.e)
  }
}

# --- top-level: format + safety net --------------------------------------------
fn format_source(src) {
  let lx = fmt_lex(src)
  match fseq(lx.toks, 0, []) {
    PR(recs, q) => {
      let body = p_seq(lx.toks, lx.cms, recs, 0, 0, 0)
      let tail = lead_comments(lx.cms, last_e(recs, 0), 1000000000, 0)
      return body + tail
    }
  }
}

# Cheap O(n) equivalence guards. The formatter only re-spaces preserved tokens, so
# a correct format has the SAME code-token sequence and the SAME comments as the
# input; either mismatch means a recognizer bug, and we fall back to the original.
fn toks_equal(a, b, i) {
  if i >= len(a) {
    return i >= len(b)
  } else {
    if i >= len(b) {
      return false
    } else {
      if a[i].value == b[i].value and a[i].kind == b[i].kind { return toks_equal(a, b, i + 1) } else { return false }
    }
  }
}

fn cms_equal(a, b, i) {
  if i >= len(a) {
    return i >= len(b)
  } else {
    if i >= len(b) {
      return false
    } else {
      if a[i].text == b[i].text { return cms_equal(a, b, i + 1) } else { return false }
    }
  }
}

grant loadSource trusted
grant emit

let src = loadSource("input.os")
let out = format_source(src)
let sl = fmt_lex(src)
let ol = fmt_lex(out)
privileged {
  if toks_equal(sl.toks, ol.toks, 0) and cms_equal(sl.cms, ol.cms, 0) { emit(out) } else { emit(src) }
}
