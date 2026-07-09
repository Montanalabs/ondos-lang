grant emit

fn even(n) {
  if n == 0 { return 1 } else { return odd(n - 1) }
}

fn odd(n) {
  if n == 0 { return 0 } else { return even(n - 1) }
}

privileged {
  emit(even(10))
  emit(odd(7))
}
