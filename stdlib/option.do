# Eidos standard library: option
#
# An optional value: Some(v) or None. Idiomatic absence handling over the
# payload-carrying variant type. Helpers are prefixed `opt_` (flat imports have
# no namespaces yet, so this avoids clashing with `result`'s helpers).

type Option = Some(v) | None

# opt_is_some(o): whether o is Some(_).
fn opt_is_some(o) {
  match o {
    Some(v) => { return true }
    None => { return false }
  }
}

# opt_unwrap_or(o, fallback): the wrapped value, or fallback if None.
fn opt_unwrap_or(o, fallback) {
  match o {
    Some(v) => { return v }
    None => { return fallback }
  }
}

# opt_map(f, o): Some(f(v)) if o is Some(v), else None.
fn opt_map(f, o) {
  match o {
    Some(v) => { return Some(f(v)) }
    None => { return None }
  }
}
