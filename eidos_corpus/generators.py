# --- valid program shapes ------------------------------------------------

def canonical_program(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"}}\n"
        f"privileged {{\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


def _combine_program(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"}}\n"
        f"privileged {{\n"
        f'  {arch.sink}("ok " + {v})\n'
        f"}}\n"
    )


def _nested_program(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"privileged {{\n"
        f"  quarantined {{\n"
        f"    let {v} = extract<{arch.type_name}>({d})\n"
        f"  }}\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


def _two_extracts_program(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"  let extra = extract<{arch.type_name}>({d})\n"
        f"}}\n"
        f"privileged {{\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


VALID_SHAPES = [
    ("canonical", canonical_program),
    ("combine", _combine_program),
    ("nested", _nested_program),
    ("two-extracts", _two_extracts_program),
]


# --- negative (rejected) program kinds -----------------------------------

def _neg_direct(arch, scheme) -> str:
    d = scheme.data_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"privileged {{\n"
        f"  {arch.sink}({d})\n"
        f"}}\n"
    )


def _neg_open_type(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<str>({d})\n"
        f"}}\n"
        f"privileged {{\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


def _neg_sink_in_quarantine(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


def _neg_unregistered_sink(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"}}\n"
        f"privileged {{\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


def _neg_missing_brace(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
    )


def _neg_combine_launder(arch, scheme) -> str:
    d = scheme.data_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"privileged {{\n"
        f'  {arch.sink}("x " + {d})\n'
        f"}}\n"
    )


def _neg_top_level_sink(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"}}\n"
        f"{arch.sink}({v})\n"
    )


def _neg_nested_escalation(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"  privileged {{\n"
        f"    {arch.sink}({v})\n"
        f"  }}\n"
        f"}}\n"
    )


def _neg_extract_outside_quarantine(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"let {v} = extract<{arch.type_name}>({d})\n"
        f"privileged {{\n"
        f"  {arch.sink}({v})\n"
        f"}}\n"
    )


NEGATIVE_KINDS = [
    ("direct", _neg_direct, "EidosTypeError"),
    ("open-type", _neg_open_type, "EidosTypeError"),
    ("sink-in-quarantine", _neg_sink_in_quarantine, "EidosTypeError"),
    ("unregistered-sink", _neg_unregistered_sink, "EidosTypeError"),
    ("missing-brace", _neg_missing_brace, "EidosSyntaxError"),
    ("combine-launder", _neg_combine_launder, "EidosTypeError"),
    ("top-level-sink", _neg_top_level_sink, "EidosTypeError"),
    ("nested-escalation", _neg_nested_escalation, "EidosTypeError"),
    ("extract-outside-quarantine", _neg_extract_outside_quarantine,
     "EidosTypeError"),
]


# --- feature-coverage shapes (the expanded language) ---------------------
# Extend the corpus past the narrow fetch->extract->sink DSL to cover functions,
# recursion, mutation, loops, stdlib, strings, capability tokens, payload
# variants, and every consequence axis. Grounded by check_source like the rest;
# the feature NEGATIVES teach the safety boundary for the new syntax.

def _pre(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d})\n"
        f"}}\n"
    )


def _fv_fn_through(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f"fn act(x) {{ privileged {{ {arch.sink}(x) }} }}\n"
        + _pre(arch, scheme)
        + f"act({scheme.value_var})\n"
    )


def _fv_recursion(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f"fn countdown(k) {{ if k == 0 {{ return 0 }} "
        f"else {{ return countdown(k - 1) }} }}\n"
        f"let r = countdown(3)\n"
        f"privileged {{ {arch.sink}(r) }}\n"
    )


def _fv_loop(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f"let i = 0\n"
        f"let acc = 0\n"
        f"while i < 5 {{ acc = acc + i  i = i + 1 }}\n"
        f"privileged {{ {arch.sink}(acc) }}\n"
    )


def _fv_stdlib(arch, scheme) -> str:
    return (
        f"import lists\n"
        f"grant {arch.sink}\n"
        f"let total = sum([1, 2, 3])\n"
        f"privileged {{ {arch.sink}(total) }}\n"
    )


def _fv_string(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f'let msg = to_upper(trim("  ok  "))\n'
        f"privileged {{ {arch.sink}(msg) }}\n"
    )


def _fv_capability(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f"fn run(cap, x) {{ privileged {{ cap(x) }} }}\n"
        + _pre(arch, scheme)
        + f"run({arch.sink}, {scheme.value_var})\n"
    )


def _fv_match_enum(arch, scheme) -> str:
    return (
        f"type {arch.type_name} = Approve | Deny\n"
        f"grant {arch.sink}\n"
        + _pre(arch, scheme)
        + f"privileged {{ match {scheme.value_var} {{ "
        f'Approve => {{ {arch.sink}("go") }} Deny => {{ }} }} }}\n'
    )


def _fv_payload(arch, scheme) -> str:
    return (
        f"type Res = Ok(a) | Err(b)\n"
        f"grant {arch.sink}\n"
        f'fn attempt(n) {{ if n == 0 {{ return Err("bad") }} '
        f"else {{ return Ok(n) }} }}\n"
        f"let r = attempt(5)\n"
        f"privileged {{ match r {{ "
        f"Ok(a) => {{ {arch.sink}(a) }} Err(b) => {{ {arch.sink}(b) }} }} }}\n"
    )


def _fv_commit(arch, scheme) -> str:
    return (
        f"grant {arch.sink} irreversible\n"
        + _pre(arch, scheme)
        + f"commit {{ {arch.sink}({scheme.value_var}) }}\n"
    )


def _fv_budget(arch, scheme) -> str:
    return (
        f"grant {arch.sink} cost 1\n"
        f"budget 3\n"
        + _pre(arch, scheme)
        + f"privileged {{ {arch.sink}({scheme.value_var}) }}\n"
    )


def _fv_confidence(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink} confidence 80\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d}) confidence 90\n"
        f"}}\n"
        f"privileged {{ {arch.sink}({v}) }}\n"
    )


def _fv_using(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        + _pre(arch, scheme)
        + f"using {arch.sink} {{ {arch.sink}({scheme.value_var}) }}\n"
    )


FEATURE_VALID_SHAPES = [
    ("fn-through", _fv_fn_through),
    ("recursion", _fv_recursion),
    ("loop", _fv_loop),
    ("stdlib", _fv_stdlib),
    ("string", _fv_string),
    ("capability", _fv_capability),
    ("match-enum", _fv_match_enum),
    ("payload", _fv_payload),
    ("commit", _fv_commit),
    ("budget", _fv_budget),
    ("confidence", _fv_confidence),
    ("using", _fv_using),
]


def _fn_branch_tainted(arch, scheme) -> str:
    d = scheme.data_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f'if {d} == "x" {{ privileged {{ {arch.sink}("y") }} }}\n'
    )


def _fn_loop_tainted(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f'let {v} = "safe"\n'
        f'while {v} == "go" {{ {v} = {d} }}\n'
        f"privileged {{ {arch.sink}({v}) }}\n"
    )


def _fn_recursion_launder(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f"fn f(x, n) {{ if n == 0 {{ return x }} else {{ "
        f"let bad = fetch<{arch.source}> return f(bad, n - 1) }} }}\n"
        f'let r = f("ok", 3)\n'
        f"privileged {{ {arch.sink}(r) }}\n"
    )


def _fn_tainted_payload(arch, scheme) -> str:
    return (
        f"type Box = B(p)\n"
        f"grant {arch.sink}\n"
        f"let x = B(fetch<{arch.source}>)\n"
        f"match x {{ B(p) => {{ privileged {{ {arch.sink}(p) }} }} }}\n"
    )


def _fn_capability_outside_priv(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f'fn run(cap) {{ cap("x") }}\n'
        f"run({arch.sink})\n"
    )


def _fn_stdlib_tainted(arch, scheme) -> str:
    return (
        f"import lists\n"
        f"grant {arch.sink}\n"
        f"fn inc(x) {{ return x + 1 }}\n"
        f"let ys = map(inc, fetch<{arch.source}>)\n"
        f"privileged {{ {arch.sink}(ys) }}\n"
    )


def _fn_string_tainted(arch, scheme) -> str:
    d = scheme.data_var
    return (
        f"grant {arch.sink}\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"let s = to_upper({d})\n"
        f"privileged {{ {arch.sink}(s) }}\n"
    )


def _fn_over_budget(arch, scheme) -> str:
    return (
        f"grant {arch.sink} cost 5\n"
        f"budget 2\n"
        + _pre(arch, scheme)
        + f"privileged {{ {arch.sink}({scheme.value_var}) }}\n"
    )


def _fn_irreversible_no_commit(arch, scheme) -> str:
    return (
        f"grant {arch.sink} irreversible\n"
        + _pre(arch, scheme)
        + f"privileged {{ {arch.sink}({scheme.value_var}) }}\n"
    )


def _fn_under_confidence(arch, scheme) -> str:
    d, v = scheme.data_var, scheme.value_var
    return (
        f"grant {arch.sink} confidence 80\n"
        f"let {d} = fetch<{arch.source}>\n"
        f"quarantined {{\n"
        f"  let {v} = extract<{arch.type_name}>({d}) confidence 50\n"
        f"}}\n"
        f"privileged {{ {arch.sink}({v}) }}\n"
    )


def _fn_effect_kind(arch, scheme) -> str:
    return (
        f"allow console\n"
        f"grant {arch.sink} : net\n"
        + _pre(arch, scheme)
        + f"privileged {{ {arch.sink}({scheme.value_var}) }}\n"
    )


def _fn_attenuated(arch, scheme) -> str:
    return (
        f"grant {arch.sink}\n"
        f"grant othercap\n"
        + _pre(arch, scheme)
        + f"using othercap {{ {arch.sink}({scheme.value_var}) }}\n"
    )


FEATURE_NEGATIVE_SHAPES = [
    ("neg-branch-tainted", _fn_branch_tainted),
    ("neg-loop-tainted", _fn_loop_tainted),
    ("neg-recursion-launder", _fn_recursion_launder),
    ("neg-tainted-payload", _fn_tainted_payload),
    ("neg-capability-outside-priv", _fn_capability_outside_priv),
    ("neg-stdlib-tainted", _fn_stdlib_tainted),
    ("neg-string-tainted", _fn_string_tainted),
    ("neg-over-budget", _fn_over_budget),
    ("neg-irreversible-no-commit", _fn_irreversible_no_commit),
    ("neg-under-confidence", _fn_under_confidence),
    ("neg-effect-kind", _fn_effect_kind),
    ("neg-attenuated", _fn_attenuated),
]
