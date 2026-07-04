# checker2.do — a TAINT CHECKER FOR EIDOS OVER A REAL AST, written in Eidos.
# The successor to the flat token-scan checker.do: it imports the self-hosted
# parser (eidos_ast), builds a genuine tree, then walks it tracking which
# variables are tainted — propagating taint through VARIABLE ALIASING (`let e =
# d`) and through pure-call arguments, which a token scan cannot see. A tainted
# value reaching a sink argument is a violation. Verdict: SAFE / UNSAFE.
import eidos_ast

grant loadSource trusted
grant emit

# Checker state threaded through the walk: the list of tainted variable names
# and the running violation count.
type St = St(tnt, bad)

fn is_sink(name) {
  return name == "send" or name == "delete" or name == "log" or name == "post"
}

# Drop every occurrence of `nm` from `xs` (so a trusted re-binding of a name
# that was previously tainted correctly clears its taint).
fn without(xs, nm, i, acc) {
  if i >= len(xs) { return acc }
  else {
    if xs[i] == nm { return without(xs, nm, i + 1, acc) }
    else { return without(xs, nm, i + 1, append(acc, xs[i])) }
  }
}

# Is expression `e` tainted, given the current tainted-name set `tnt`?
fn taint_of(e, tnt) {
  match e {
    Fetch(src) => { return true }
    Extract(ty, inner, conf) => { return false }   # extract is the trust bridge
    VarRef(nm) => { return includes(tnt, nm) }      # aliasing: inherit the source's taint
    IntLit(v) => { return false }
    Call(nm, ar) => { return taint_any(ar, tnt, 0) } # a value derived from tainted args is tainted
    Bin(op, l, r) => { return taint_of(l, tnt) or taint_of(r, tnt) }  # taint flows through operators
    Prog(ss) => { return false }
    Let(nm, x) => { return false }
    Quar(bd) => { return false }
    Priv(bd) => { return false }
    Commit(bd) => { return false }
    Using(caps, bd) => { return false }
    FnDef(fname, ps, body) => { return false }
    Ret(e) => { return false }
    If(c, tb, eb) => { return false }
    While(c, wb) => { return false }
    Asgn(nm, e) => { return false }
    RecLit(fnames, fvals) => { return taint_any(fvals, tnt, 0) }  # any tainted field taints the record
    FieldAcc(rec, fname) => { return taint_of(rec, tnt) }          # conservative: inherit record taint
    ListLit(elems) => { return taint_any(elems, tnt, 0) }          # any tainted element taints the list
    MapLit(kexprs, vexprs) => { return taint_any(kexprs, tnt, 0) or taint_any(vexprs, tnt, 0) }
    IndexAcc(cont, idx) => { return taint_of(cont, tnt) or taint_of(idx, tnt) }
    TypeDecl(tname, vnames, arities) => { return false }
    Match(scrut, arms) => { return false }
    Import(mname) => { return false }
    Grant(names, mods) => { return false }
    StrLit(sv) => { return false }
    BoolLit(bv) => { return false }
    Budget(n) => { return false }
    Allow(kinds) => { return false }
  }
}

fn taint_any(ar, tnt, i) {
  if i >= len(ar) { return false }
  else {
    if taint_of(ar[i], tnt) { return true }
    else { return taint_any(ar, tnt, i + 1) }
  }
}

fn check_stmts(ss, i, st) {
  if i >= len(ss) { return st }
  else {
    match check_stmt(ss[i], st) {
      St(t, b) => { return check_stmts(ss, i + 1, St(t, b)) }
    }
  }
}

fn check_stmt(nd, st) {
  match st {
    St(tnt, bad) => {
      match nd {
        Let(nm, e) => {
          let cleared = without(tnt, nm, 0, [])
          if taint_of(e, tnt) { return St(append(cleared, nm), bad) }
          else { return St(cleared, bad) }
        }
        Quar(bd) => { return check_stmts(bd, 0, St(tnt, bad)) }
        Priv(bd) => { return check_stmts(bd, 0, St(tnt, bad)) }
        Commit(bd) => { return check_stmts(bd, 0, St(tnt, bad)) }
        Using(caps, bd) => { return check_stmts(bd, 0, St(tnt, bad)) }
        Call(nm, ar) => {
          if is_sink(nm) and taint_any(ar, tnt, 0) { return St(tnt, bad + 1) }
          else { return St(tnt, bad) }
        }
        Asgn(nm, e) => {
          let cleared = without(tnt, nm, 0, [])
          if taint_of(e, tnt) { return St(append(cleared, nm), bad) }
          else { return St(cleared, bad) }
        }
        If(c, tb, eb) => {
          match check_stmts(tb, 0, St(tnt, bad)) {
            St(t2, b2) => { return check_stmts(eb, 0, St(t2, b2)) }
          }
        }
        While(c, wb) => { return check_stmts(wb, 0, St(tnt, bad)) }
        Prog(ss) => { return St(tnt, bad) }
        Fetch(src) => { return St(tnt, bad) }
        Extract(ty, e, conf) => { return St(tnt, bad) }
        VarRef(nm) => { return St(tnt, bad) }
        IntLit(v) => { return St(tnt, bad) }
        FnDef(fname, ps, body) => { return St(tnt, bad) }  # bodies not inter-procedurally checked here
        Ret(e) => { return St(tnt, bad) }
        Bin(op, l, r) => { return St(tnt, bad) }
        RecLit(fnames, fvals) => { return St(tnt, bad) }
        FieldAcc(rec, fname) => { return St(tnt, bad) }
        ListLit(elems) => { return St(tnt, bad) }
        MapLit(kexprs, vexprs) => { return St(tnt, bad) }
        IndexAcc(cont, idx) => { return St(tnt, bad) }
        TypeDecl(tname, vnames, arities) => { return St(tnt, bad) }
        Match(scrut, arms) => { return St(tnt, bad) }
        Import(mname) => { return St(tnt, bad) }
        Grant(names, mods) => { return St(tnt, bad) }
        StrLit(sv) => { return St(tnt, bad) }
        BoolLit(bv) => { return St(tnt, bad) }
        Budget(n) => { return St(tnt, bad) }
        Allow(kinds) => { return St(tnt, bad) }
      }
    }
  }
}

fn check_program(tree) {
  match tree {
    Prog(ss) => { return check_stmts(ss, 0, St([], 0)) }
    Let(nm, e) => { return St([], 0) }
    Quar(bd) => { return St([], 0) }
    Priv(bd) => { return St([], 0) }
    Commit(bd) => { return St([], 0) }
    Using(caps, bd) => { return St([], 0) }
    Fetch(src) => { return St([], 0) }
    Extract(ty, e, conf) => { return St([], 0) }
    Call(nm, ar) => { return St([], 0) }
    VarRef(nm) => { return St([], 0) }
    IntLit(v) => { return St([], 0) }
    FnDef(fname, ps, body) => { return St([], 0) }
    Ret(e) => { return St([], 0) }
    If(c, tb, eb) => { return St([], 0) }
    While(c, wb) => { return St([], 0) }
    Asgn(nm, e) => { return St([], 0) }
    Bin(op, l, r) => { return St([], 0) }
    RecLit(fnames, fvals) => { return St([], 0) }
    FieldAcc(rec, fname) => { return St([], 0) }
    ListLit(elems) => { return St([], 0) }
    MapLit(kexprs, vexprs) => { return St([], 0) }
    IndexAcc(cont, idx) => { return St([], 0) }
    TypeDecl(tname, vnames, arities) => { return St([], 0) }
    Match(scrut, arms) => { return St([], 0) }
    Import(mname) => { return St([], 0) }
    Grant(names, mods) => { return St([], 0) }
    StrLit(sv) => { return St([], 0) }
    BoolLit(bv) => { return St([], 0) }
    Budget(n) => { return St([], 0) }
    Allow(kinds) => { return St([], 0) }
  }
}

let src = loadSource("input.do")
let result = check_program(parse_program(lex(src)))
privileged {
  match result {
    St(t, b) => {
      if b == 0 { emit("SAFE") } else { emit("UNSAFE") }
    }
  }
}
