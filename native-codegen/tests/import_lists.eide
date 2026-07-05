import lists
grant emit

fn dbl(x) { return x * 2 }

fn add(a, b) { return a + b }

let ys = map(dbl, [1, 2, 3, 4])
privileged {
  emit(sum(ys))
  emit(reduce(add, 0, ys))
  emit(len(range(6)))
}
