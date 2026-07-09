grant emit

fn fib(n) {
  if n < 2 { return n } else { return fib(n - 1) + fib(n - 2) }
}

privileged { emit(fib(10)) }
