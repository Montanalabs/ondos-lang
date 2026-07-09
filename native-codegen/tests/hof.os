grant emit

fn inc(x) { return x + 1 }

fn dbl(x) { return x * 2 }

fn twice(f, n) { return f(f(n)) }

fn apply(f, x) { return f(x) }

fn pick(flag) {
  if flag { return inc } else { return dbl }
}

let g = pick(false)
privileged {
  emit(twice(inc, 40))
  emit(apply(dbl, 21))
  emit(g(10))
}
