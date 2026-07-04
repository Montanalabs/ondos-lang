# stdlib/lists

Eidos standard library: **lists**.

Higher-order operations over lists, built on recursion + first-class functions.
Every function here is **pure** — no capabilities, no effects — and carries the
consequence system automatically: applied to trusted data it yields trusted
results; applied to tainted data it is rejected (you must `extract` first), since
a tainted list's length is tainted and a loop cannot branch on tainted data.

Public API: `map`, `filter`, `reduce`, `sum`, `reverse`, `range`, `includes`,
`find_index`, `take`, `drop`, `any`, `all`, `concat`, `first`, `last`, `product`.
The `_`-prefixed functions are module-private helpers.

- **@pure**

### `fn map(f, xs)`

A new list of `f` applied to each element of `xs`, in order.
- **@param** f — the transform, applied to each element
- **@param** xs — the input list
- **@returns** — a list the same length as `xs`
- **@pure**
- **@taint** flows xs — taint of `xs` reaches the result

### `fn filter(pred, xs)`

The elements of `xs` for which `pred` returns true, in order.
- **@param** pred — a predicate returning a bool
- **@param** xs — the input list
- **@returns** — the retained elements
- **@pure**
- **@taint** flows xs

### `fn reduce(f, init, xs)`

Left fold: `f(...f(f(init, xs[0]), xs[1])..., xs[n-1])`.
- **@param** f — the combining function `(acc, element) -> acc`
- **@param** init — the initial accumulator
- **@param** xs — the input list
- **@returns** — the final accumulator
- **@pure**
- **@taint** flows init,xs

### `fn sum(xs)`

The sum of a list of ints (dogfoods `reduce` + a function value).
- **@param** xs — a list of ints
- **@returns** — their sum, or 0 for an empty list
- **@pure**
- **@taint** flows xs

### `fn reverse(xs)`

The list in reverse order.
- **@param** xs — the input list
- **@returns** — `xs` reversed
- **@pure**
- **@taint** flows xs

### `fn range(n)`

The list `[0, 1, ..., n-1]`.
- **@param** n — the (trusted) length
- **@returns** — the ascending range
- **@pure**

### `fn includes(xs, x)`

Whether `x` is an element of `xs`.
- **@param** xs — the list to search
- **@param** x — the element to look for
- **@returns** — true if found
- **@pure**
- **@taint** flows xs,x

### `fn find_index(xs, x)`

The index of the first `x` in `xs`, or -1 if absent.
- **@param** xs — the list to search
- **@param** x — the element to look for
- **@returns** — the 0-based index, or -1
- **@pure**

### `fn take(xs, n)`

The first `n` elements of `xs` (or all, if `n > len(xs)`).
- **@param** xs — the input list
- **@param** n — how many to take
- **@returns** — a prefix of `xs`
- **@pure**
- **@taint** flows xs

### `fn drop(xs, n)`

All but the first `n` elements of `xs`.
- **@param** xs — the input list
- **@param** n — how many to drop
- **@returns** — a suffix of `xs`
- **@pure**
- **@taint** flows xs

### `fn any(pred, xs)`

Whether `pred` holds for at least one element of `xs`.
- **@param** pred — a predicate
- **@param** xs — the input list
- **@returns** — true if any element satisfies `pred`
- **@pure**
- **@taint** flows xs

### `fn all(pred, xs)`

Whether `pred` holds for every element of `xs`.
- **@param** pred — a predicate
- **@param** xs — the input list
- **@returns** — true if all elements satisfy `pred` (vacuously true if empty)
- **@pure**
- **@taint** flows xs

### `fn concat(xs, ys)`

`xs` followed by every element of `ys`.
- **@param** xs — the first list
- **@param** ys — the list to append
- **@returns** — the concatenation
- **@pure**
- **@taint** flows xs,ys

### `fn first(xs)`

The first element of a non-empty list.
- **@param** xs — a non-empty list
- **@returns** — `xs[0]`
- **@pure**
- **@panics** if `xs` is empty (index out of range)
- **@taint** flows xs

### `fn last(xs)`

The last element of a non-empty list.
- **@param** xs — a non-empty list
- **@returns** — `xs[len(xs) - 1]`
- **@pure**
- **@panics** if `xs` is empty (index out of range)
- **@taint** flows xs

### `fn product(xs)`

The product of a list of ints (dogfoods `reduce`).
- **@param** xs — a list of ints
- **@returns** — their product, or 1 for an empty list
- **@pure**
- **@taint** flows xs
