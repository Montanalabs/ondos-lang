#! Ondos standard library: **lists**.
#!
#! Higher-order operations over lists, built on recursion + first-class functions.
#! Every function here is **pure** — no capabilities, no effects — and carries the
#! consequence system automatically: applied to trusted data it yields trusted
#! results; applied to tainted data it is rejected (you must `extract` first), since
#! a tainted list's length is tainted and a loop cannot branch on tainted data.
#!
#! Public API: `map`, `filter`, `reduce`, `sum`, `reverse`, `range`, `includes`,
#! `find_index`, `take`, `drop`, `any`, `all`, `concat`, `first`, `last`, `product`.
#! The `_`-prefixed functions are module-private helpers.
#!
#! @pure

## A new list of `f` applied to each element of `xs`, in order.
## @param f — the transform, applied to each element
## @param xs — the input list
## @returns — a list the same length as `xs`
## @pure
## @taint flows xs — taint of `xs` reaches the result
fn map(f, xs) { return _map_loop(f, xs, 0, []) }

fn _map_loop(f, xs, i, acc) {
  if i == len(xs) { return acc } else { return _map_loop(f, xs, i + 1, append(acc, f(xs[i]))) }
}

## The elements of `xs` for which `pred` returns true, in order.
## @param pred — a predicate returning a bool
## @param xs — the input list
## @returns — the retained elements
## @pure
## @taint flows xs
fn filter(pred, xs) { return _filter_loop(pred, xs, 0, []) }

fn _filter_loop(pred, xs, i, acc) {
  if i == len(xs) {
    return acc
  } else {
    if pred(xs[i]) { return _filter_loop(pred, xs, i + 1, append(acc, xs[i])) } else { return _filter_loop(pred, xs, i + 1, acc) }
  }
}

## Left fold: `f(...f(f(init, xs[0]), xs[1])..., xs[n-1])`.
## @param f — the combining function `(acc, element) -> acc`
## @param init — the initial accumulator
## @param xs — the input list
## @returns — the final accumulator
## @pure
## @taint flows init,xs
fn reduce(f, init, xs) { return _reduce_loop(f, init, xs, 0) }

fn _reduce_loop(f, acc, xs, i) {
  if i == len(xs) { return acc } else { return _reduce_loop(f, f(acc, xs[i]), xs, i + 1) }
}

fn _add(a, b) { return a + b }

## The sum of a list of ints (dogfoods `reduce` + a function value).
## @param xs — a list of ints
## @returns — their sum, or 0 for an empty list
## @pure
## @taint flows xs
fn sum(xs) { return reduce(_add, 0, xs) }

## The list in reverse order.
## @param xs — the input list
## @returns — `xs` reversed
## @pure
## @taint flows xs
fn reverse(xs) { return _reverse_loop(xs, len(xs), []) }

fn _reverse_loop(xs, i, acc) {
  if i == 0 { return acc } else { return _reverse_loop(xs, i - 1, append(acc, xs[i - 1])) }
}

## The list `[0, 1, ..., n-1]`.
## @param n — the (trusted) length
## @returns — the ascending range
## @pure
fn range(n) { return _range_loop(0, n, []) }

fn _range_loop(i, n, acc) {
  if i == n { return acc } else { return _range_loop(i + 1, n, append(acc, i)) }
}

## Whether `x` is an element of `xs`.
## @param xs — the list to search
## @param x — the element to look for
## @returns — true if found
## @pure
## @taint flows xs,x
fn includes(xs, x) { return _includes_loop(xs, x, 0) }

fn _includes_loop(xs, x, i) {
  if i == len(xs) {
    return false
  } else {
    if xs[i] == x { return true } else { return _includes_loop(xs, x, i + 1) }
  }
}

## The index of the first `x` in `xs`, or -1 if absent.
## @param xs — the list to search
## @param x — the element to look for
## @returns — the 0-based index, or -1
## @pure
fn find_index(xs, x) { return _find_loop(xs, x, 0) }

fn _find_loop(xs, x, i) {
  if i == len(xs) {
    return -1
  } else {
    if xs[i] == x { return i } else { return _find_loop(xs, x, i + 1) }
  }
}

## The first `n` elements of `xs` (or all, if `n > len(xs)`).
## @param xs — the input list
## @param n — how many to take
## @returns — a prefix of `xs`
## @pure
## @taint flows xs
fn take(xs, n) { return _take_loop(xs, n, 0, []) }

fn _take_loop(xs, n, i, acc) {
  if i == n {
    return acc
  } else {
    if i == len(xs) { return acc } else { return _take_loop(xs, n, i + 1, append(acc, xs[i])) }
  }
}

## All but the first `n` elements of `xs`.
## @param xs — the input list
## @param n — how many to drop
## @returns — a suffix of `xs`
## @pure
## @taint flows xs
fn drop(xs, n) { return _drop_loop(xs, n, 0, []) }

fn _drop_loop(xs, n, i, acc) {
  if i == len(xs) {
    return acc
  } else {
    if i >= n { return _drop_loop(xs, n, i + 1, append(acc, xs[i])) } else { return _drop_loop(xs, n, i + 1, acc) }
  }
}

## Whether `pred` holds for at least one element of `xs`.
## @param pred — a predicate
## @param xs — the input list
## @returns — true if any element satisfies `pred`
## @pure
## @taint flows xs
fn any(pred, xs) { return _any_loop(pred, xs, 0) }

fn _any_loop(pred, xs, i) {
  if i == len(xs) {
    return false
  } else {
    if pred(xs[i]) { return true } else { return _any_loop(pred, xs, i + 1) }
  }
}

## Whether `pred` holds for every element of `xs`.
## @param pred — a predicate
## @param xs — the input list
## @returns — true if all elements satisfy `pred` (vacuously true if empty)
## @pure
## @taint flows xs
fn all(pred, xs) { return _all_loop(pred, xs, 0) }

fn _all_loop(pred, xs, i) {
  if i == len(xs) {
    return true
  } else {
    if pred(xs[i]) { return _all_loop(pred, xs, i + 1) } else { return false }
  }
}

## `xs` followed by every element of `ys`.
## @param xs — the first list
## @param ys — the list to append
## @returns — the concatenation
## @pure
## @taint flows xs,ys
fn concat(xs, ys) { return _concat_loop(xs, ys, 0) }

fn _concat_loop(acc, ys, i) {
  if i == len(ys) { return acc } else { return _concat_loop(append(acc, ys[i]), ys, i + 1) }
}

## The first element of a non-empty list.
## @param xs — a non-empty list
## @returns — `xs[0]`
## @pure
## @panics if `xs` is empty (index out of range)
## @taint flows xs
fn first(xs) { return xs[0] }

## The last element of a non-empty list.
## @param xs — a non-empty list
## @returns — `xs[len(xs) - 1]`
## @pure
## @panics if `xs` is empty (index out of range)
## @taint flows xs
fn last(xs) { return xs[len(xs) - 1] }

fn _mul(a, b) { return a * b }

## The product of a list of ints (dogfoods `reduce`).
## @param xs — a list of ints
## @returns — their product, or 1 for an empty list
## @pure
## @taint flows xs
fn product(xs) { return reduce(_mul, 1, xs) }
