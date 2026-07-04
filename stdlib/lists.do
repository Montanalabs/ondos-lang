# Eidos standard library: lists
#
# Higher-order operations over lists, built on recursion + first-class
# functions. All functions are pure (no effects) and carry the consequence
# system automatically: applied to trusted data they yield trusted results;
# applied to tainted data they are rejected (you must `extract` first), since a
# tainted list's length is tainted and the loop cannot branch on it.
#
# Public API: map, filter, reduce, sum. The `_`-prefixed functions are
# module-private (callable here, but not exposed to importers and unable to
# collide with the importing program's names).

# map(f, xs): a new list of f applied to each element of xs.
fn map(f, xs) {
  return _map_loop(f, xs, 0, [])
}

fn _map_loop(f, xs, i, acc) {
  if i == len(xs) {
    return acc
  } else {
    return _map_loop(f, xs, i + 1, append(acc, f(xs[i])))
  }
}

# filter(pred, xs): the elements of xs for which pred returns true, in order.
fn filter(pred, xs) {
  return _filter_loop(pred, xs, 0, [])
}

fn _filter_loop(pred, xs, i, acc) {
  if i == len(xs) {
    return acc
  } else {
    if pred(xs[i]) {
      return _filter_loop(pred, xs, i + 1, append(acc, xs[i]))
    } else {
      return _filter_loop(pred, xs, i + 1, acc)
    }
  }
}

# reduce(f, init, xs): left fold — f(...f(f(init, xs[0]), xs[1])..., xs[n-1]).
fn reduce(f, init, xs) {
  return _reduce_loop(f, init, xs, 0)
}

fn _reduce_loop(f, acc, xs, i) {
  if i == len(xs) {
    return acc
  } else {
    return _reduce_loop(f, f(acc, xs[i]), xs, i + 1)
  }
}

# _add(a, b): integer addition as a function value, to seed sum's fold.
fn _add(a, b) {
  return a + b
}

# sum(xs): the sum of a list of ints (dogfoods reduce + a function value).
fn sum(xs) {
  return reduce(_add, 0, xs)
}

# reverse(xs): the list in reverse order.
fn reverse(xs) {
  return _reverse_loop(xs, len(xs), [])
}

fn _reverse_loop(xs, i, acc) {
  if i == 0 {
    return acc
  } else {
    return _reverse_loop(xs, i - 1, append(acc, xs[i - 1]))
  }
}

# range(n): [0, 1, ..., n-1].
fn range(n) {
  return _range_loop(0, n, [])
}

fn _range_loop(i, n, acc) {
  if i == n {
    return acc
  } else {
    return _range_loop(i + 1, n, append(acc, i))
  }
}

# includes(xs, x): whether x is an element of xs.
fn includes(xs, x) {
  return _includes_loop(xs, x, 0)
}

fn _includes_loop(xs, x, i) {
  if i == len(xs) {
    return false
  } else {
    if xs[i] == x {
      return true
    } else {
      return _includes_loop(xs, x, i + 1)
    }
  }
}

# find_index(xs, x): the index of the first x in xs, or -1 if absent.
fn find_index(xs, x) {
  return _find_loop(xs, x, 0)
}

fn _find_loop(xs, x, i) {
  if i == len(xs) {
    return -1
  } else {
    if xs[i] == x {
      return i
    } else {
      return _find_loop(xs, x, i + 1)
    }
  }
}

# take(xs, n): the first n elements (or all, if n > len).
fn take(xs, n) {
  return _take_loop(xs, n, 0, [])
}

fn _take_loop(xs, n, i, acc) {
  if i == n {
    return acc
  } else {
    if i == len(xs) {
      return acc
    } else {
      return _take_loop(xs, n, i + 1, append(acc, xs[i]))
    }
  }
}

# drop(xs, n): all but the first n elements.
fn drop(xs, n) {
  return _drop_loop(xs, n, 0, [])
}

fn _drop_loop(xs, n, i, acc) {
  if i == len(xs) {
    return acc
  } else {
    if i >= n {
      return _drop_loop(xs, n, i + 1, append(acc, xs[i]))
    } else {
      return _drop_loop(xs, n, i + 1, acc)
    }
  }
}

# any(pred, xs): whether pred holds for at least one element.
fn any(pred, xs) {
  return _any_loop(pred, xs, 0)
}

fn _any_loop(pred, xs, i) {
  if i == len(xs) {
    return false
  } else {
    if pred(xs[i]) {
      return true
    } else {
      return _any_loop(pred, xs, i + 1)
    }
  }
}

# all(pred, xs): whether pred holds for every element.
fn all(pred, xs) {
  return _all_loop(pred, xs, 0)
}

fn _all_loop(pred, xs, i) {
  if i == len(xs) {
    return true
  } else {
    if pred(xs[i]) {
      return _all_loop(pred, xs, i + 1)
    } else {
      return false
    }
  }
}

# concat(xs, ys): xs followed by every element of ys.
fn concat(xs, ys) {
  return _concat_loop(xs, ys, 0)
}

fn _concat_loop(acc, ys, i) {
  if i == len(ys) {
    return acc
  } else {
    return _concat_loop(append(acc, ys[i]), ys, i + 1)
  }
}

# first(xs) / last(xs): the ends of a non-empty list.
fn first(xs) {
  return xs[0]
}

fn last(xs) {
  return xs[len(xs) - 1]
}

# product(xs): the product of a list of ints (dogfoods reduce).
fn _mul(a, b) {
  return a * b
}

fn product(xs) {
  return reduce(_mul, 1, xs)
}
