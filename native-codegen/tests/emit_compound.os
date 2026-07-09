grant emit
type T = Wrap(x) | Nil
privileged {
  emit([1, 2, 3])
  emit({ a : 1, b : 2 })
  emit(Wrap(9))
}
