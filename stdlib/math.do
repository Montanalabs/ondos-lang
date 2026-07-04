# Eidos standard library: math
#
# Pure integer math built on recursion + the arithmetic builtins (abs/min/max/
# mod). Public API below; `_`-prefixed functions are module-private.

# square(x): x squared.
fn square(x) {
  return x * x
}

# cube(x): x cubed.
fn cube(x) {
  return x * x * x
}

# pow(base, exp): base raised to a non-negative integer exp.
fn pow(base, exp) {
  return _pow_loop(base, exp, 1)
}

fn _pow_loop(base, exp, acc) {
  if exp == 0 {
    return acc
  } else {
    return _pow_loop(base, exp - 1, acc * base)
  }
}

# factorial(n): n! for n >= 0.
fn factorial(n) {
  if n == 0 {
    return 1
  } else {
    return n * factorial(n - 1)
  }
}

# gcd(a, b): greatest common divisor (Euclid).
fn gcd(a, b) {
  if b == 0 {
    return a
  } else {
    return gcd(b, mod(a, b))
  }
}

# is_even(n) / is_odd(n): parity predicates.
fn is_even(n) {
  return mod(n, 2) == 0
}

fn is_odd(n) {
  return mod(n, 2) == 1
}

# max_of(xs) / min_of(xs): extremes of a non-empty list of ints.
fn max_of(xs) {
  return _max_loop(xs, 1, xs[0])
}

fn _max_loop(xs, i, best) {
  if i == len(xs) {
    return best
  } else {
    return _max_loop(xs, i + 1, max(best, xs[i]))
  }
}

fn min_of(xs) {
  return _min_loop(xs, 1, xs[0])
}

fn _min_loop(xs, i, best) {
  if i == len(xs) {
    return best
  } else {
    return _min_loop(xs, i + 1, min(best, xs[i]))
  }
}
