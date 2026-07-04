# A LEXER FOR EIDOS, WRITTEN IN EIDOS — a concrete step toward self-hosting.
# It reads its input source as TRUSTED (you vouch for your own source), then
# tokenizes it into IDENT / INT / PUNCT tokens (whitespace-skipped), branching
# on each character (which only trusted data permits). Output: one line per
# token plus a count.
import lists
import strings

grant loadSource trusted
grant emit

fn char_at(s, i) { return substring(s, i, i + 1) }
fn is_digit(c) { return c >= "0" and c <= "9" }
fn is_alpha(c) {
  return (c >= "a" and c <= "z") or (c >= "A" and c <= "Z") or c == "_"
}
fn is_alnum(c) { return is_alpha(c) or is_digit(c) }
fn is_space(c) { return c == " " or c == "\n" or c == "\t" }

# scan forward from i while pred holds; returns the end index (a fold via a
# first-class predicate).
fn scan_while(s, i, pred) {
  if i == len(s) {
    return i
  } else {
    if pred(char_at(s, i)) {
      return scan_while(s, i + 1, pred)
    } else {
      return i
    }
  }
}

fn lex(s) { return lex_loop(s, 0, []) }

fn lex_loop(s, i, toks) {
  if i == len(s) {
    return toks
  } else {
    let c = char_at(s, i)
    if is_space(c) {
      return lex_loop(s, i + 1, toks)
    } else {
      if is_alpha(c) {
        let e = scan_while(s, i, is_alnum)
        return lex_loop(s, e, append(toks, {kind: "IDENT", value: substring(s, i, e)}))
      } else {
        if is_digit(c) {
          let e = scan_while(s, i, is_digit)
          return lex_loop(s, e, append(toks, {kind: "INT", value: substring(s, i, e)}))
        } else {
          return lex_loop(s, i + 1, append(toks, {kind: "PUNCT", value: c}))
        }
      }
    }
  }
}

fn report(toks, i) {
  if i == len(toks) {
    return 0
  } else {
    privileged { emit(toks[i].kind + " " + toks[i].value) }
    return report(toks, i + 1)
  }
}

let src = loadSource("input.do")
let tokens = lex(src)
privileged { emit("token count") }
privileged { emit(len(tokens)) }
let done = report(tokens, 0)
