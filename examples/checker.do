# A TAINT CHECKER FOR EIDOS, WRITTEN IN EIDOS — the core injection-safety
# invariant, self-hosted. It lexes source (read as trusted), then scans the
# token stream tracking which variables are tainted (assigned from `fetch`), and
# flags a violation if a tainted variable is passed to a sink without first
# crossing an `extract`. Verdict: SAFE / UNSAFE. (Subset: it recognizes the
# fetch / extract / sink pattern, ignoring block nesting — the essence of the
# real checker's trust axis, expressed in Eidos.)
import lists
import strings

grant loadSource trusted
grant emit

# --- lexer (chars -> tokens) --------------------------------------------
fn char_at(s, i) { return substring(s, i, i + 1) }
fn is_digit(c) { return c >= "0" and c <= "9" }
fn is_alpha(c) {
  return (c >= "a" and c <= "z") or (c >= "A" and c <= "Z") or c == "_"
}
fn is_alnum(c) { return is_alpha(c) or is_digit(c) }
fn is_space(c) { return c == " " or c == "\n" or c == "\t" }

fn scan_while(s, i, pred) {
  if i == len(s) { return i }
  else {
    if pred(char_at(s, i)) { return scan_while(s, i + 1, pred) }
    else { return i }
  }
}

fn lex(s) { return lex_loop(s, 0, []) }
fn lex_loop(s, i, toks) {
  if i == len(s) { return toks }
  else {
    let c = char_at(s, i)
    if is_space(c) { return lex_loop(s, i + 1, toks) }
    else {
      if is_alnum(c) {
        let e = scan_while(s, i, is_alnum)
        return lex_loop(s, e, append(toks, {kind: "WORD", value: substring(s, i, e)}))
      } else {
        return lex_loop(s, i + 1, append(toks, {kind: "PUNCT", value: c}))
      }
    }
  }
}

# --- token accessors (bounds-safe) --------------------------------------
fn val_at(toks, i) {
  if i >= len(toks) { return "" } else { return toks[i].value }
}

# --- taint checker over the token stream --------------------------------
fn is_sink(name) {
  return name == "send" or name == "delete" or name == "log" or name == "post"
}

# check_loop: returns the number of injection violations found.
fn check_loop(toks, i, tainted, bad) {
  if i >= len(toks) {
    return bad
  } else {
    # `let X = fetch ...`  -> X is tainted
    if val_at(toks, i) == "let" and val_at(toks, i + 2) == "=" and val_at(toks, i + 3) == "fetch" {
      return check_loop(toks, i + 4, append(tainted, val_at(toks, i + 1)), bad)
    } else {
      # `let X = extract ...`  -> X is trusted (crosses the boundary)
      if val_at(toks, i) == "let" and val_at(toks, i + 2) == "=" and val_at(toks, i + 3) == "extract" {
        return check_loop(toks, i + 4, tainted, bad)
      } else {
        # `sink ( X )`  -> violation if X is tainted
        if is_sink(val_at(toks, i)) and val_at(toks, i + 1) == "(" and val_at(toks, i + 3) == ")" {
          if includes(tainted, val_at(toks, i + 2)) {
            return check_loop(toks, i + 4, tainted, bad + 1)
          } else {
            return check_loop(toks, i + 4, tainted, bad)
          }
        } else {
          # `if X ...` -> violation if X is tainted (branch on untrusted data)
          if val_at(toks, i) == "if" and includes(tainted, val_at(toks, i + 1)) {
            return check_loop(toks, i + 2, tainted, bad + 1)
          } else {
            return check_loop(toks, i + 1, tainted, bad)
          }
        }
      }
    }
  }
}

fn check(src) { return check_loop(lex(src), 0, [], 0) }

let src = loadSource("input.do")
let violations = check(src)
privileged {
  if violations == 0 {
    emit("SAFE")
  } else {
    emit("UNSAFE")
  }
}
