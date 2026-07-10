grant emit

fn fact(n) {
  if n <= 1 { return 1 } else { return n * fact(n - 1) }
}

privileged { emit(fact(5)) }
