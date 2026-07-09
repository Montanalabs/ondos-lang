#! ondos-info — emit hover facts for the language server (ondos-lsp): the domain of
#! each declared type, the modifiers on each granted capability, and which type each
#! variant belongs to. One tab-separated fact per line:
#!   TYPE   <name>   <v1 | v2(a, b) | ...>
#!   GRANT  <name>   <cost 5 irreversible ...>
#!   VARIANT<name>   <type>
#! The server matches the identifier under the cursor against these facts. Compiled
#! to a native binary via ondosc; reads its input from loadSource (via $ONDOS_INPUT).
#!
#! @requires loadSource — reads the input module
#! @effect io — emits the fact table to stdout
grant loadSource trusted
grant emit

import ondos_ast

## Join a list of strings with `sep` between elements.
fn sep_join(xs, i, sep) {
  if i >= len(xs) { return "" } else {
    if i == 0 { return xs[i] + sep_join(xs, i + 1, sep) } else { return sep + xs[i] + sep_join(xs, i + 1, sep) }
  }
}

## Render one variant as `Name` or `Name(T1, T2)` from its payload type names.
fn variant_str(vn, pts) {
  if len(pts) == 0 { return vn } else { return vn + "(" + sep_join(pts, 0, ", ") + ")" }
}

## Render a type's full domain: `A | B(x) | C`.
fn variants_domain(vnames, ptypes, i) {
  if i >= len(vnames) { return "" } else {
    let one = variant_str(vnames[i], ptypes[i])
    if i == 0 { return one + variants_domain(vnames, ptypes, i + 1) } else { return " | " + one + variants_domain(vnames, ptypes, i + 1) }
  }
}

## One `VARIANT <name> <type> <line>` per variant (line = its type's declaration line).
fn variant_lines(vnames, tname, ln, i) {
  if i >= len(vnames) { return "" } else {
    return "VARIANT\t" + vnames[i] + "\t" + tname + "\t" + int_to_str(ln) + "\n" + variant_lines(vnames, tname, ln, i + 1)
  }
}

## One `GRANT <name> <modifiers> <line>` per granted capability.
fn grant_lines(names, mods, ln, i) {
  if i >= len(names) { return "" } else {
    return "GRANT\t" + names[i] + "\t" + sep_join(mods[i], 0, " ") + "\t" + int_to_str(ln) + "\n" + grant_lines(names, mods, ln, i + 1)
  }
}

## A function's signature: `name(p1, p2)`.
fn fn_sig(fname, ps) { return fname + "(" + sep_join(ps, 0, ", ") + ")" }

## Index of the topmost `##` line in the contiguous doc block ending at `idx`
## (or idx + 1 if the line at idx is not a doc line).
fn doc_top(lines, idx) {
  if idx < 0 { return idx + 1 } else {
    if idx >= len(lines) { return idx + 1 } else {
      if starts_with(trim(lines[idx]), "##") { return doc_top(lines, idx - 1) } else { return idx + 1 }
    }
  }
}

## Emit a `DOC <name> <text> <line>` fact for each doc line in [i, stop).
fn doc_emit(lines, i, stop, name, ln) {
  if i >= stop { return "" } else {
    let content = trim(substring(trim(lines[i]), 2, len(trim(lines[i]))))
    return "DOC\t" + name + "\t" + content + "\t" + int_to_str(ln) + "\n" + doc_emit(lines, i + 1, stop, name, ln)
  }
}

## The `##` doc block immediately above the declaration at 1-based line `ln`, as
## one DOC fact per line (in source order), or "" if there is none.
fn doc_facts(lines, name, ln) {
  if ln <= 1 { return "" } else { return doc_emit(lines, doc_top(lines, ln - 2), ln - 1, name, ln) }
}

## Emit the facts for one top-level statement. Each fact is
## KIND<TAB>NAME<TAB>INFO<TAB>LINE — the line drives go-to-definition, the info drives hover.
fn info_stmt(nd, lines) {
  match nd {
    TypeDecl(tname, vnames, ptypes, ln) => { return "TYPE\t" + tname + "\t" + variants_domain(vnames, ptypes, 0) + "\t" + int_to_str(ln) + "\n" + variant_lines(vnames, tname, ln, 0) + doc_facts(lines, tname, ln) }
    Grant(names, mods, ln) => { return grant_lines(names, mods, ln, 0) }
    FnDef(fname, ps, body, ln) => { return "FN\t" + fname + "\t" + fn_sig(fname, ps) + "\t" + int_to_str(ln) + "\n" + doc_facts(lines, fname, ln) }
    Import(mname) => { return "IMPORT\t" + mname + "\t\t0\n" }
    _ => { return "" }
  }
}

fn info_stmts(ss, i, lines) {
  if i >= len(ss) { return "" } else { return info_stmt(ss[i], lines) + info_stmts(ss, i + 1, lines) }
}

fn program_stmts(tree) {
  match tree { Prog(ss) => { return ss } _ => { return [] } }
}

let src = loadSource("input.os")
let tree = parse_program(lex(src))
let lines = split(src, "\n")
privileged { emit(info_stmts(program_stmts(tree), 0, lines)) }
