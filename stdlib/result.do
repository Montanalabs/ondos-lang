# Eidos standard library: result
#
# A fallible outcome: Ok(v) or Err(e). Idiomatic error handling over the
# payload-carrying variant type. Helpers are prefixed `res_` (flat imports have
# no namespaces yet, so this avoids clashing with `option`'s helpers).

type Result = Ok(v) | Err(e)

# res_is_ok(r): whether r is Ok(_).
fn res_is_ok(r) {
  match r {
    Ok(v) => { return true }
    Err(e) => { return false }
  }
}

# res_unwrap_or(r, fallback): the Ok value, or fallback if Err.
fn res_unwrap_or(r, fallback) {
  match r {
    Ok(v) => { return v }
    Err(e) => { return fallback }
  }
}

# res_map(f, r): Ok(f(v)) if r is Ok(v), else the original Err.
fn res_map(f, r) {
  match r {
    Ok(v) => { return Ok(f(v)) }
    Err(e) => { return Err(e) }
  }
}
