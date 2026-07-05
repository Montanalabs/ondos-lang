#! Eidos standard library: **math**.
#!
#! Pure integer math built on recursion + the arithmetic builtins (`abs`/`min`/
#! `max`/`mod`). Public API: `square`, `cube`, `pow`, `factorial`, `gcd`,
#! `is_even`, `is_odd`, `max_of`, `min_of`. `_`-prefixed functions are private.
#!
#! @pure

## `x` squared.
## @param x — an int
## @returns — `x * x`
## @pure
fn square(x) { return x * x }

## `x` cubed.
## @param x — an int
## @returns — `x * x * x`
## @pure
fn cube(x) { return x * x * x }

## `base` raised to a non-negative integer power.
## @param base — the base
## @param exp — a non-negative exponent
## @returns — `base ** exp` (1 when `exp == 0`)
## @pure
fn pow(base, exp) {
  return _pow_loop(base, exp, 1)
}
fn _pow_loop(base, exp, acc) {
  if exp == 0 { return acc } else { return _pow_loop(base, exp - 1, acc * base) }
}

## `n!` for `n >= 0`.
## @param n — a non-negative int
## @returns — the factorial of `n`
## @pure
fn factorial(n) {
  if n == 0 { return 1 } else { return n * factorial(n - 1) }
}

## Greatest common divisor (Euclid's algorithm).
## @param a — an int
## @param b — an int
## @returns — the GCD of `a` and `b`
## @pure
fn gcd(a, b) {
  if b == 0 { return a } else { return gcd(b, mod(a, b)) }
}

## Whether `n` is even.
## @param n — an int
## @returns — true if `n` is divisible by 2
## @pure
fn is_even(n) { return mod(n, 2) == 0 }

## Whether `n` is odd.
## @param n — an int
## @returns — true if `n` is not divisible by 2
## @pure
fn is_odd(n) { return mod(n, 2) == 1 }

## The largest element of a non-empty list of ints.
## @param xs — a non-empty list
## @returns — the maximum
## @pure
## @panics if `xs` is empty
## @taint flows xs
fn max_of(xs) {
  return _max_loop(xs, 1, xs[0])
}
fn _max_loop(xs, i, best) {
  if i == len(xs) { return best } else { return _max_loop(xs, i + 1, max(best, xs[i])) }
}

## The smallest element of a non-empty list of ints.
## @param xs — a non-empty list
## @returns — the minimum
## @pure
## @panics if `xs` is empty
## @taint flows xs
fn min_of(xs) {
  return _min_loop(xs, 1, xs[0])
}
fn _min_loop(xs, i, best) {
  if i == len(xs) { return best } else { return _min_loop(xs, i + 1, min(best, xs[i])) }
}
