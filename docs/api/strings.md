# stdlib/strings

Eidos standard library: **strings**.

Higher-level string helpers built on the string builtins + recursion. Applied
to trusted text they yield trusted results; over tainted text they are rejected
(a tainted length can't drive the loop). Public API: `is_empty`, `join`, `repeat`.

- **@pure**

### `fn is_empty(s)`

Whether `s` has length 0.
- **@param** s — the string
- **@returns** — true if empty
- **@pure**

### `fn join(xs, sep)`

Concatenate a list of strings, separated by `sep`.
- **@param** xs — the strings to join
- **@param** sep — the separator inserted between elements
- **@returns** — the joined string ("" for an empty list)
- **@pure**
- **@taint** flows xs,sep

### `fn repeat(s, n)`

`s` concatenated `n` times.
- **@param** s — the string to repeat
- **@param** n — the repeat count
- **@returns** — `s` repeated `n` times ("" if n == 0)
- **@pure**
- **@taint** flows s
