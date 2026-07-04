# stdlib/math

Eidos standard library: **math**.

Pure integer math built on recursion + the arithmetic builtins (`abs`/`min`/
`max`/`mod`). Public API: `square`, `cube`, `pow`, `factorial`, `gcd`,
`is_even`, `is_odd`, `max_of`, `min_of`. `_`-prefixed functions are private.

- **@pure**

### `fn square(x)`

`x` squared.
- **@param** x — an int
- **@returns** — `x * x`
- **@pure**

### `fn cube(x)`

`x` cubed.
- **@param** x — an int
- **@returns** — `x * x * x`
- **@pure**

### `fn pow(base, exp)`

`base` raised to a non-negative integer power.
- **@param** base — the base
- **@param** exp — a non-negative exponent
- **@returns** — `base ** exp` (1 when `exp == 0`)
- **@pure**

### `fn factorial(n)`

`n!` for `n >= 0`.
- **@param** n — a non-negative int
- **@returns** — the factorial of `n`
- **@pure**

### `fn gcd(a, b)`

Greatest common divisor (Euclid's algorithm).
- **@param** a — an int
- **@param** b — an int
- **@returns** — the GCD of `a` and `b`
- **@pure**

### `fn is_even(n)`

Whether `n` is even.
- **@param** n — an int
- **@returns** — true if `n` is divisible by 2
- **@pure**

### `fn is_odd(n)`

Whether `n` is odd.
- **@param** n — an int
- **@returns** — true if `n` is not divisible by 2
- **@pure**

### `fn max_of(xs)`

The largest element of a non-empty list of ints.
- **@param** xs — a non-empty list
- **@returns** — the maximum
- **@pure**
- **@panics** if `xs` is empty
- **@taint** flows xs

### `fn min_of(xs)`

The smallest element of a non-empty list of ints.
- **@param** xs — a non-empty list
- **@returns** — the minimum
- **@pure**
- **@panics** if `xs` is empty
- **@taint** flows xs
