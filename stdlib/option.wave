#! Ondos standard library: **option**.
#!
#! An optional value: `Some(v)` or `None` — idiomatic absence handling over the
#! payload-carrying variant type. Helpers are prefixed `opt_` (flat imports have no
#! namespaces yet, so this avoids clashing with `result`'s helpers).
#!
#! @pure

## An optional value: present (`Some(v)`) or absent (`None`).
type Option = Some(v) | None

## Whether `o` is `Some(_)`.
## @param o — an Option
## @returns — true if present
## @pure
fn opt_is_some(o) {
  match o {
    Some(v) => { return true }
    None => { return false }
  }
}

## The wrapped value, or `fallback` if `None`.
## @param o — an Option
## @param fallback — the value to use when `o` is `None`
## @returns — `v` if `Some(v)`, else `fallback`
## @pure
## @taint flows o,fallback
fn opt_unwrap_or(o, fallback) {
  match o {
    Some(v) => { return v }
    None => { return fallback }
  }
}

## `Some(f(v))` if `o` is `Some(v)`, else `None`.
## @param f — the transform applied to a present value
## @param o — an Option
## @returns — the mapped Option
## @pure
## @taint flows o
fn opt_map(f, o) {
  match o {
    Some(v) => { return Some(f(v)) }
    None => { return None }
  }
}
