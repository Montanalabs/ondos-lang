#! ondoc — the Ondos documentation generator. Extracts ondoc comments from a
#! source file and emits Markdown: `#!` lines document the module; a run of `##`
#! lines documents the `fn`/`type` that immediately follows. See docs/ondoc.md.
#! Compiled to a native binary via ondosc.
#!
#! @requires loadSource — reads the input module (via $ONDOS_INPUT)
#! @effect io — emits the Markdown to stdout
grant loadSource trusted
grant emit

## Does the trimmed line begin with prefix `p`?
## @param line — a source line
## @param p — the prefix to test
## @returns — true if `line`, trimmed, starts with `p`
## @pure
fn has_prefix(line, p) { return starts_with(trim(line), p) }

## Strip a leading `##`/`#!` marker (and one optional space) from a doc line.
## @param line — a `##` or `#!` line
## @returns — the doc text after the marker
## @pure
fn strip_marker(line) {
  let t = trim(line)
  let rest = substring(t, 2, len(t))
  if len(rest) > 0 {
    if substring(rest, 0, 1) == " " { return substring(rest, 1, len(rest)) } else { return rest }
  } else {
    return ""
  }
}

## The signature of a `fn`/`type` line, without its trailing body brace.
## @param t — a trimmed `fn ...`/`type ...` line
## @returns — the signature text
## @pure
fn sig_of(t) {
  let cut = index_of(t, "{")
  if cut >= 0 { return trim(substring(t, 0, cut)) } else { return t }
}

## Is a trimmed line the start of a documentable item (`fn`/`type`)?
## @pure
fn is_item(t) {
  if starts_with(t, "fn ") {
    return true
  } else {
    if starts_with(t, "type ") { return true } else { return false }
  }
}

## Render one doc line to Markdown: an `@`-prefixed tag line becomes a bold bullet.
## @param line — a stripped doc line
## @returns — a Markdown line (newline-terminated)
## @pure
fn render_line(line) {
  if starts_with(line, "@") {
    let sp = index_of(line, " ")
    if sp > 0 { return "- **" + substring(line, 0, sp) + "** " + substring(line, sp + 1, len(line)) + "\n" } else { return "- **" + line + "**\n" }
  } else {
    return line + "\n"
  }
}

## Render a list of stripped doc lines to Markdown.
## @param lines — the doc block
## @returns — the rendered Markdown
## @pure
fn _render_doc(lines, i, acc) {
  if i >= len(lines) { return acc } else { return _render_doc(lines, i + 1, acc + render_line(lines[i])) }
}

## Extraction state: the pending doc block, the module-doc lines, and the output.
type St = St(pending, modlines, out)

## Walk the source lines, associating each `##` block with the next `fn`/`type`.
## @param lines — the source split into lines
## @param st — the running extraction state
## @returns — the final state
## @pure
fn _walk(lines, i, st) {
  if i >= len(lines) {
    return st
  } else {
    match st {
      St(pending, modlines, out) => {
        let line = lines[i]
        let t = trim(line)
        if has_prefix(line, "#!") {
          return _walk(lines, i + 1, St(pending, append(modlines, strip_marker(line)), out))
        } else {
          if has_prefix(line, "##") {
            return _walk(lines, i + 1, St(append(pending, strip_marker(line)), modlines, out))
          } else {
            if is_item(t) {
              if len(pending) > 0 {
                let item = "\n### `" + sig_of(t) + "`\n\n" + _render_doc(pending, 0, "")
                return _walk(lines, i + 1, St([], modlines, out + item))
              } else {
                return _walk(lines, i + 1, St([], modlines, out))
              }
            } else {
              return _walk(lines, i + 1, St([], modlines, out))
            }
          }
        }
      }
    }
  }
}

let src = loadSource("input.os")
match _walk(split(src, "\n"), 0, St([], [], "")) {
  St(pending, modlines, out) => {
    privileged { emit(_render_doc(modlines, 0, "") + out) }
  }
}
