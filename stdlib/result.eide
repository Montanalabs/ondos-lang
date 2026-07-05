#! Eidos standard library: **result**.
#!
#! A fallible outcome: `Ok(v)` or `Err(e)` — idiomatic error handling over the
#! payload-carrying variant type. Helpers are prefixed `res_` (flat imports have no
#! namespaces yet, so this avoids clashing with `option`'s helpers).
#!
#! @pure

## A fallible outcome: success (`Ok(v)`) or failure (`Err(e)`).
type Result = Ok(v) | Err(e)

## Whether `r` is `Ok(_)`.
## @param r — a Result
## @returns — true on success
## @pure
fn res_is_ok(r) {
  match r {
    Ok(v) => { return true }
    Err(e) => { return false }
  }
}

## The `Ok` value, or `fallback` if `Err`.
## @param r — a Result
## @param fallback — the value to use on failure
## @returns — `v` if `Ok(v)`, else `fallback`
## @pure
## @taint flows r,fallback
fn res_unwrap_or(r, fallback) {
  match r {
    Ok(v) => { return v }
    Err(e) => { return fallback }
  }
}

## `Ok(f(v))` if `r` is `Ok(v)`, else the original `Err`.
## @param f — the transform applied to a success value
## @param r — a Result
## @returns — the mapped Result
## @pure
## @taint flows r
fn res_map(f, r) {
  match r {
    Ok(v) => { return Ok(f(v)) }
    Err(e) => { return Err(e) }
  }
}
