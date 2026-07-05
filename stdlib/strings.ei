#! Eidos standard library: **strings**.
#!
#! Higher-level string helpers built on the string builtins + recursion. Applied
#! to trusted text they yield trusted results; over tainted text they are rejected
#! (a tainted length can't drive the loop). Public API: `is_empty`, `join`, `repeat`.
#!
#! @pure

## Whether `s` has length 0.
## @param s — the string
## @returns — true if empty
## @pure
fn is_empty(s) {
  return len(s) == 0
}

## Concatenate a list of strings, separated by `sep`.
## @param xs — the strings to join
## @param sep — the separator inserted between elements
## @returns — the joined string ("" for an empty list)
## @pure
## @taint flows xs,sep
fn join(xs, sep) {
  if len(xs) == 0 { return "" } else { return _join_loop(xs, sep, 1, xs[0]) }
}
fn _join_loop(xs, sep, i, acc) {
  if i == len(xs) { return acc } else { return _join_loop(xs, sep, i + 1, acc + sep + xs[i]) }
}

## `s` concatenated `n` times.
## @param s — the string to repeat
## @param n — the repeat count
## @returns — `s` repeated `n` times ("" if n == 0)
## @pure
## @taint flows s
fn repeat(s, n) {
  return _repeat_loop(s, n, "")
}
fn _repeat_loop(s, n, acc) {
  if n == 0 { return acc } else { return _repeat_loop(s, n - 1, acc + s) }
}
