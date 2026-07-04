# Eidos standard library: strings
#
# Higher-level string helpers built on the string builtins + recursion. Applied
# to trusted text they yield trusted results; over tainted text they are
# rejected (a tainted length can't drive the loop).

# is_empty(s): whether s has length 0.
fn is_empty(s) {
  return len(s) == 0
}

# join(xs, sep): concatenate a list of strings, separated by sep.
fn join(xs, sep) {
  if len(xs) == 0 {
    return ""
  } else {
    return _join_loop(xs, sep, 1, xs[0])
  }
}

fn _join_loop(xs, sep, i, acc) {
  if i == len(xs) {
    return acc
  } else {
    return _join_loop(xs, sep, i + 1, acc + sep + xs[i])
  }
}

# repeat(s, n): s concatenated n times.
fn repeat(s, n) {
  return _repeat_loop(s, n, "")
}

fn _repeat_loop(s, n, acc) {
  if n == 0 {
    return acc
  } else {
    return _repeat_loop(s, n - 1, acc + s)
  }
}
