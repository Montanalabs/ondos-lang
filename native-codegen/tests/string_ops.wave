grant emit
let s = "  Hello,World  "
let t = trim(s)
privileged {
  emit(to_upper(t))
  emit(len(split(t, ",")))
  emit(index_of(t, "World"))
  emit(replace(t, ",", " "))
}
