#include "ondos_rt.h"
Value f_map(const Value *argv);
Value f__map_loop(const Value *argv);
Value f_filter(const Value *argv);
Value f__filter_loop(const Value *argv);
Value f_reduce(const Value *argv);
Value f__reduce_loop(const Value *argv);
Value f__add(const Value *argv);
Value f_sum(const Value *argv);
Value f_reverse(const Value *argv);
Value f__reverse_loop(const Value *argv);
Value f_range(const Value *argv);
Value f__range_loop(const Value *argv);
Value f_includes(const Value *argv);
Value f__includes_loop(const Value *argv);
Value f_find_index(const Value *argv);
Value f__find_loop(const Value *argv);
Value f_take(const Value *argv);
Value f__take_loop(const Value *argv);
Value f_drop(const Value *argv);
Value f__drop_loop(const Value *argv);
Value f_any(const Value *argv);
Value f__any_loop(const Value *argv);
Value f_all(const Value *argv);
Value f__all_loop(const Value *argv);
Value f_concat(const Value *argv);
Value f__concat_loop(const Value *argv);
Value f_first(const Value *argv);
Value f_last(const Value *argv);
Value f__mul(const Value *argv);
Value f_product(const Value *argv);
Value f_is_empty(const Value *argv);
Value f_join(const Value *argv);
Value f__join_loop(const Value *argv);
Value f_repeat(const Value *argv);
Value f__repeat_loop(const Value *argv);
Value f_char_at(const Value *argv);
Value f_is_digit(const Value *argv);
Value f_is_alpha(const Value *argv);
Value f_is_alnum(const Value *argv);
Value f_is_space(const Value *argv);
Value f_is_not_newline(const Value *argv);
Value f_scan_while(const Value *argv);
Value f_lex_count_nl(const Value *argv);
Value f_lex(const Value *argv);
Value f_lex_loop(const Value *argv);
Value f_scan_string(const Value *argv);
Value f_unescape(const Value *argv);
Value f_tok_kind(const Value *argv);
Value f_tok_val(const Value *argv);
Value f_tok_line(const Value *argv);
Value f_parse_program(const Value *argv);
Value f_parse_seq(const Value *argv);
Value f_parse_stmt(const Value *argv);
Value f_parse_let(const Value *argv);
Value f_parse_import(const Value *argv);
Value f_parse_import_tail(const Value *argv);
Value f_parse_block(const Value *argv);
Value f_parse_fn(const Value *argv);
Value f_parse_params(const Value *argv);
Value f_parse_return(const Value *argv);
Value f_parse_if(const Value *argv);
Value f_parse_while(const Value *argv);
Value f_parse_type(const Value *argv);
Value f_parse_variants(const Value *argv);
Value f_count_ptypes(const Value *argv);
Value f_parse_match(const Value *argv);
Value f_parse_arms(const Value *argv);
Value f_parse_arm(const Value *argv);
Value f_parse_binds(const Value *argv);
Value f_parse_using(const Value *argv);
Value f_parse_allow(const Value *argv);
Value f_parse_grant(const Value *argv);
Value f_parse_grant_entries(const Value *argv);
Value f_scan_mods(const Value *argv);
Value f_parse_stmt_expr(const Value *argv);
Value f_var_name(const Value *argv);
Value f_parse_expr(const Value *argv);
Value f_parse_or(const Value *argv);
Value f_parse_or_tail(const Value *argv);
Value f_parse_and(const Value *argv);
Value f_parse_and_tail(const Value *argv);
Value f_is_cmp(const Value *argv);
Value f_parse_cmp(const Value *argv);
Value f_parse_add(const Value *argv);
Value f_parse_add_tail(const Value *argv);
Value f_parse_mul(const Value *argv);
Value f_parse_postfix(const Value *argv);
Value f_parse_postfix_tail(const Value *argv);
Value f_parse_mul_tail(const Value *argv);
Value f_parse_atom(const Value *argv);
Value f_parse_list(const Value *argv);
Value f_parse_list_elems(const Value *argv);
Value f_parse_map(const Value *argv);
Value f_parse_map_entries(const Value *argv);
Value f_parse_record(const Value *argv);
Value f_parse_rec_fields(const Value *argv);
Value f_parse_fetch(const Value *argv);
Value f_parse_extract(const Value *argv);
Value f_parse_call(const Value *argv);
Value f_parse_args(const Value *argv);
Value f_render(const Value *argv);
Value f_int_to_str(const Value *argv);
Value f_render_list(const Value *argv);
Value f_join_strs(const Value *argv);
Value f_c_escape(const Value *argv);
Value f_cstr(const Value *argv);
Value f_int_str(const Value *argv);
Value f_is_variant(const Value *argv);
Value f_mods_is_sink(const Value *argv);
Value f_add_sinks(const Value *argv);
Value f_collect_sinks(const Value *argv);
Value f_all_nullary(const Value *argv);
Value f_quoted_join(const Value *argv);
Value f_emit_domains(const Value *argv);
Value f_has_type(const Value *argv);
Value f_get_vnames(const Value *argv);
Value f_get_ptypes(const Value *argv);
Value f_is_closed(const Value *argv);
Value f_variants_closed(const Value *argv);
Value f_payloads_closed(const Value *argv);
Value f_payload_roots(const Value *argv);
Value f_desc_set(const Value *argv);
Value f_add_closure(const Value *argv);
Value f_add_variants(const Value *argv);
Value f_add_payloads(const Value *argv);
Value f_emit_fwds(const Value *argv);
Value f_ptype_refs(const Value *argv);
Value f_arg_arrays(const Value *argv);
Value f_variant_rows(const Value *argv);
Value f_emit_descs(const Value *argv);
Value f_c_binop(const Value *argv);
Value f_dec_pad4(const Value *argv);
Value f_dec_strip0(const Value *argv);
Value f_dec_scaled(const Value *argv);
Value f_gen_expr(const Value *argv);
Value f_call_args(const Value *argv);
Value f_is_builtin_c(const Value *argv);
Value f_gen_callexpr(const Value *argv);
Value f_gen_arglist(const Value *argv);
Value f_gen_call_stmt(const Value *argv);
Value f_gen_stmts(const Value *argv);
Value f_gen_stmt(const Value *argv);
Value f_gen_binds(const Value *argv);
Value f_gen_arm(const Value *argv);
Value f_gen_arms(const Value *argv);
Value f_gen_match(const Value *argv);
Value f_collect_fns(const Value *argv);
Value f_unpack_params(const Value *argv);
Value f_gen_protos(const Value *argv);
Value f_gen_fndefs(const Value *argv);
Value f_emit_program(const Value *argv);
Value f_prog_stmts_c(const Value *argv);
Value f_collect_imports_c(const Value *argv);
Value f_resolve_all_c(const Value *argv);
Value f_compile_c(const Value *argv);
Value f_map(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_xs = argv[1];
  return f__map_loop((const Value[]){v_f, v_xs, on_int(0), on_list(0, 0)});
  return on_unit();
}
Value f__map_loop(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  return f__map_loop((const Value[]){v_f, v_xs, on_add(v_i, on_int(1)), on_append(v_acc, on_call(v_f, (const Value[]){on_index(v_xs, v_i)}, 1))});
  }
  return on_unit();
}
Value f_filter(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  return f__filter_loop((const Value[]){v_pred, v_xs, on_int(0), on_list(0, 0)});
  return on_unit();
}
Value f__filter_loop(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  if (on_truthy(on_call(v_pred, (const Value[]){on_index(v_xs, v_i)}, 1))) {
  return f__filter_loop((const Value[]){v_pred, v_xs, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, v_i))});
  } else {
  return f__filter_loop((const Value[]){v_pred, v_xs, on_add(v_i, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_reduce(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_init = argv[1];
  Value v_xs = argv[2];
  return f__reduce_loop((const Value[]){v_f, v_init, v_xs, on_int(0)});
  return on_unit();
}
Value f__reduce_loop(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_acc = argv[1];
  Value v_xs = argv[2];
  Value v_i = argv[3];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  return f__reduce_loop((const Value[]){v_f, on_call(v_f, (const Value[]){v_acc, on_index(v_xs, v_i)}, 2), v_xs, on_add(v_i, on_int(1))});
  }
  return on_unit();
}
Value f__add(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  return on_add(v_a, v_b);
  return on_unit();
}
Value f_sum(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return f_reduce((const Value[]){on_fn("_add", (void*)f__add), on_int(0), v_xs});
  return on_unit();
}
Value f_reverse(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return f__reverse_loop((const Value[]){v_xs, on_len(v_xs), on_list(0, 0)});
  return on_unit();
}
Value f__reverse_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return v_acc;
  } else {
  return f__reverse_loop((const Value[]){v_xs, on_sub(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, on_sub(v_i, on_int(1))))});
  }
  return on_unit();
}
Value f_range(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  return f__range_loop((const Value[]){on_int(0), v_n, on_list(0, 0)});
  return on_unit();
}
Value f__range_loop(const Value *argv) {
  (void)argv;
  Value v_i = argv[0];
  Value v_n = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(v_i, v_n))) {
  return v_acc;
  } else {
  return f__range_loop((const Value[]){on_add(v_i, on_int(1)), v_n, on_append(v_acc, v_i)});
  }
  return on_unit();
}
Value f_includes(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  return f__includes_loop((const Value[]){v_xs, v_x, on_int(0)});
  return on_unit();
}
Value f__includes_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return on_bool(0);
  } else {
  if (on_truthy(on_eq(on_index(v_xs, v_i), v_x))) {
  return on_bool(1);
  } else {
  return f__includes_loop((const Value[]){v_xs, v_x, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_find_index(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  return f__find_loop((const Value[]){v_xs, v_x, on_int(0)});
  return on_unit();
}
Value f__find_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return on_sub(on_int(0), on_int(1));
  } else {
  if (on_truthy(on_eq(on_index(v_xs, v_i), v_x))) {
  return v_i;
  } else {
  return f__find_loop((const Value[]){v_xs, v_x, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_take(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  return f__take_loop((const Value[]){v_xs, v_n, on_int(0), on_list(0, 0)});
  return on_unit();
}
Value f__take_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_eq(v_i, v_n))) {
  return v_acc;
  } else {
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  return f__take_loop((const Value[]){v_xs, v_n, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, v_i))});
  }
  }
  return on_unit();
}
Value f_drop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  return f__drop_loop((const Value[]){v_xs, v_n, on_int(0), on_list(0, 0)});
  return on_unit();
}
Value f__drop_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  if (on_truthy(on_ge(v_i, v_n))) {
  return f__drop_loop((const Value[]){v_xs, v_n, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, v_i))});
  } else {
  return f__drop_loop((const Value[]){v_xs, v_n, on_add(v_i, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_any(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  return f__any_loop((const Value[]){v_pred, v_xs, on_int(0)});
  return on_unit();
}
Value f__any_loop(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return on_bool(0);
  } else {
  if (on_truthy(on_call(v_pred, (const Value[]){on_index(v_xs, v_i)}, 1))) {
  return on_bool(1);
  } else {
  return f__any_loop((const Value[]){v_pred, v_xs, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_all(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  return f__all_loop((const Value[]){v_pred, v_xs, on_int(0)});
  return on_unit();
}
Value f__all_loop(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return on_bool(1);
  } else {
  if (on_truthy(on_call(v_pred, (const Value[]){on_index(v_xs, v_i)}, 1))) {
  return f__all_loop((const Value[]){v_pred, v_xs, on_add(v_i, on_int(1))});
  } else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_concat(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_ys = argv[1];
  return f__concat_loop((const Value[]){v_xs, v_ys, on_int(0)});
  return on_unit();
}
Value f__concat_loop(const Value *argv) {
  (void)argv;
  Value v_acc = argv[0];
  Value v_ys = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_eq(v_i, on_len(v_ys)))) {
  return v_acc;
  } else {
  return f__concat_loop((const Value[]){on_append(v_acc, on_index(v_ys, v_i)), v_ys, on_add(v_i, on_int(1))});
  }
  return on_unit();
}
Value f_first(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return on_index(v_xs, on_int(0));
  return on_unit();
}
Value f_last(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return on_index(v_xs, on_sub(on_len(v_xs), on_int(1)));
  return on_unit();
}
Value f__mul(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  return on_mul(v_a, v_b);
  return on_unit();
}
Value f_product(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return f_reduce((const Value[]){on_fn("_mul", (void*)f__mul), on_int(1), v_xs});
  return on_unit();
}
Value f_is_empty(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return on_eq(on_len(v_s), on_int(0));
  return on_unit();
}
Value f_join(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_sep = argv[1];
  if (on_truthy(on_eq(on_len(v_xs), on_int(0)))) {
  return on_str("");
  } else {
  return f__join_loop((const Value[]){v_xs, v_sep, on_int(1), on_index(v_xs, on_int(0))});
  }
  return on_unit();
}
Value f__join_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_sep = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_eq(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  return f__join_loop((const Value[]){v_xs, v_sep, on_add(v_i, on_int(1)), on_add(on_add(v_acc, v_sep), on_index(v_xs, v_i))});
  }
  return on_unit();
}
Value f_repeat(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_n = argv[1];
  return f__repeat_loop((const Value[]){v_s, v_n, on_str("")});
  return on_unit();
}
Value f__repeat_loop(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_n = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(v_n, on_int(0)))) {
  return v_acc;
  } else {
  return f__repeat_loop((const Value[]){v_s, on_sub(v_n, on_int(1)), on_add(v_acc, v_s)});
  }
  return on_unit();
}
Value f_char_at(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  return on_substring(v_s, v_i, on_add(v_i, on_int(1)));
  return on_unit();
}
Value f_is_digit(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_bool(on_truthy(on_ge(v_c, on_str("0"))) && on_truthy(on_le(v_c, on_str("9"))));
  return on_unit();
}
Value f_is_alpha(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_ge(v_c, on_str("a"))) && on_truthy(on_le(v_c, on_str("z"))))) || on_truthy(on_bool(on_truthy(on_ge(v_c, on_str("A"))) && on_truthy(on_le(v_c, on_str("Z"))))))) || on_truthy(on_eq(v_c, on_str("_"))));
  return on_unit();
}
Value f_is_alnum(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_bool(on_truthy(f_is_alpha((const Value[]){v_c})) || on_truthy(f_is_digit((const Value[]){v_c})));
  return on_unit();
}
Value f_is_space(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_bool(on_truthy(on_bool(on_truthy(on_eq(v_c, on_str(" "))) || on_truthy(on_eq(v_c, on_str("\n"))))) || on_truthy(on_eq(v_c, on_str("	"))));
  return on_unit();
}
Value f_is_not_newline(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_ne(v_c, on_str("\n"));
  return on_unit();
}
Value f_scan_while(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_pred = argv[2];
  if (on_truthy(on_eq(v_i, on_len(v_s)))) {
  return v_i;
  } else {
  if (on_truthy(on_call(v_pred, (const Value[]){f_char_at((const Value[]){v_s, v_i})}, 1))) {
  return f_scan_while((const Value[]){v_s, on_add(v_i, on_int(1)), v_pred});
  } else {
  return v_i;
  }
  }
  return on_unit();
}
Value f_lex_count_nl(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_e = argv[2];
  Value v_n = argv[3];
  if (on_truthy(on_ge(v_i, v_e))) {
  return v_n;
  } else {
  if (on_truthy(on_eq(f_char_at((const Value[]){v_s, v_i}), on_str("\n")))) {
  return f_lex_count_nl((const Value[]){v_s, on_add(v_i, on_int(1)), v_e, on_add(v_n, on_int(1))});
  } else {
  return f_lex_count_nl((const Value[]){v_s, on_add(v_i, on_int(1)), v_e, v_n});
  }
  }
  return on_unit();
}
Value f_lex(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return f_lex_loop((const Value[]){v_s, on_int(0), on_list(0, 0), on_int(1)});
  return on_unit();
}
Value f_lex_loop(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_toks = argv[2];
  Value v_ln = argv[3];
  if (on_truthy(on_eq(v_i, on_len(v_s)))) {
  return v_toks;
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (on_truthy(on_eq(v_c, on_str("\n")))) {
  return f_lex_loop((const Value[]){v_s, on_add(v_i, on_int(1)), v_toks, on_add(v_ln, on_int(1))});
  } else {
  if (on_truthy(f_is_space((const Value[]){v_c}))) {
  return f_lex_loop((const Value[]){v_s, on_add(v_i, on_int(1)), v_toks, v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("#")))) {
  return f_lex_loop((const Value[]){v_s, f_scan_while((const Value[]){v_s, v_i, on_fn("is_not_newline", (void*)f_is_not_newline)}), v_toks, v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("\"")))) {
  { Value _m = f_scan_string((const Value[]){v_s, on_add(v_i, on_int(1)), on_str("")});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_str = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_lex_loop((const Value[]){v_s, v_e, on_append(v_toks, on_rec((const char*[]){"kind", "value", "line"}, (Value[]){on_str("STR"), v_str, v_ln}, 3)), f_lex_count_nl((const Value[]){v_s, v_i, v_e, v_ln})});
  }
  }
  } else {
  if (on_truthy(f_is_alpha((const Value[]){v_c}))) {
  Value v_e = f_scan_while((const Value[]){v_s, v_i, on_fn("is_alnum", (void*)f_is_alnum)});
  return f_lex_loop((const Value[]){v_s, v_e, on_append(v_toks, on_rec((const char*[]){"kind", "value", "line"}, (Value[]){on_str("IDENT"), on_substring(v_s, v_i, v_e), v_ln}, 3)), v_ln});
  } else {
  if (on_truthy(f_is_digit((const Value[]){v_c}))) {
  Value v_e = f_scan_while((const Value[]){v_s, v_i, on_fn("is_digit", (void*)f_is_digit)});
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_lt(on_add(v_e, on_int(1)), on_len(v_s))) && on_truthy(on_eq(f_char_at((const Value[]){v_s, v_e}), on_str("."))))) && on_truthy(f_is_digit((const Value[]){f_char_at((const Value[]){v_s, on_add(v_e, on_int(1))})}))))) {
  Value v_e2 = f_scan_while((const Value[]){v_s, on_add(v_e, on_int(1)), on_fn("is_digit", (void*)f_is_digit)});
  return f_lex_loop((const Value[]){v_s, v_e2, on_append(v_toks, on_rec((const char*[]){"kind", "value", "line"}, (Value[]){on_str("DEC"), on_substring(v_s, v_i, v_e2), v_ln}, 3)), v_ln});
  } else {
  return f_lex_loop((const Value[]){v_s, v_e, on_append(v_toks, on_rec((const char*[]){"kind", "value", "line"}, (Value[]){on_str("INT"), on_substring(v_s, v_i, v_e), v_ln}, 3)), v_ln});
  }
  } else {
  Value v_c2 = f_char_at((const Value[]){v_s, on_add(v_i, on_int(1))});
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_c, on_str("="))) || on_truthy(on_eq(v_c, on_str("<"))))) || on_truthy(on_eq(v_c, on_str(">"))))) || on_truthy(on_eq(v_c, on_str("!"))))) && on_truthy(on_eq(v_c2, on_str("="))))) || on_truthy(on_bool(on_truthy(on_eq(v_c, on_str("="))) && on_truthy(on_eq(v_c2, on_str(">")))))))) {
  return f_lex_loop((const Value[]){v_s, on_add(v_i, on_int(2)), on_append(v_toks, on_rec((const char*[]){"kind", "value", "line"}, (Value[]){on_str("PUNCT"), on_add(v_c, v_c2), v_ln}, 3)), v_ln});
  } else {
  return f_lex_loop((const Value[]){v_s, on_add(v_i, on_int(1)), on_append(v_toks, on_rec((const char*[]){"kind", "value", "line"}, (Value[]){on_str("PUNCT"), v_c, v_ln}, 3)), v_ln});
  }
  }
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_scan_string(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_s)))) {
  return on_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (on_truthy(on_eq(v_c, on_str("\"")))) {
  return on_enumv("PR", (Value[]){v_acc, on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(v_c, on_str("\\")))) {
  return f_scan_string((const Value[]){v_s, on_add(v_i, on_int(2)), on_add(v_acc, f_unescape((const Value[]){f_char_at((const Value[]){v_s, on_add(v_i, on_int(1))})}))});
  } else {
  return f_scan_string((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(v_acc, v_c)});
  }
  }
  }
  return on_unit();
}
Value f_unescape(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  if (on_truthy(on_eq(v_e, on_str("n")))) {
  return on_str("\n");
  } else {
  if (on_truthy(on_eq(v_e, on_str("t")))) {
  return on_str("	");
  } else {
  if (on_truthy(on_eq(v_e, on_str("\\")))) {
  return on_str("\\");
  } else {
  if (on_truthy(on_eq(v_e, on_str("\"")))) {
  return on_str("\"");
  } else {
  return v_e;
  }
  }
  }
  }
  return on_unit();
}
Value f_tok_kind(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_toks)))) {
  return on_str("EOF");
  } else {
  return on_field(on_index(v_toks, v_i), "kind");
  }
  return on_unit();
}
Value f_tok_val(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_toks)))) {
  return on_str("");
  } else {
  return on_field(on_index(v_toks, v_i), "value");
  }
  return on_unit();
}
Value f_tok_line(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_toks)))) {
  return on_int(0);
  } else {
  return on_field(on_index(v_toks, v_i), "line");
  }
  return on_unit();
}
Value f_parse_program(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  { Value _m = f_parse_seq((const Value[]){v_toks, on_int(0), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_ss = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  return on_enumv("Prog", (Value[]){v_ss}, 1);
  }
  }
  return on_unit();
}
Value f_parse_seq(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_toks)))) {
  return on_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("}")))) {
  return on_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  { Value _m = f_parse_stmt((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_nd = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  if (on_truthy(on_le(v_ps, v_i))) {
  return f_parse_seq((const Value[]){v_toks, on_add(v_i, on_int(1)), on_append(v_acc, v_nd)});
  } else {
  return f_parse_seq((const Value[]){v_toks, v_ps, on_append(v_acc, v_nd)});
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_stmt(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_k = f_tok_val((const Value[]){v_toks, v_i});
  if (on_truthy(on_eq(v_k, on_str("let")))) {
  return f_parse_let((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("import")))) {
  return f_parse_import((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("grant")))) {
  return f_parse_grant((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("budget")))) {
  return on_enumv("PR", (Value[]){on_enumv("Budget", (Value[]){f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))})}, 1), on_add(v_i, on_int(2))}, 2);
  } else {
  if (on_truthy(on_eq(v_k, on_str("allow")))) {
  return f_parse_allow((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0)});
  } else {
  if (on_truthy(on_eq(v_k, on_str("fn")))) {
  return f_parse_fn((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("return")))) {
  return f_parse_return((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("if")))) {
  return f_parse_if((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("while")))) {
  return f_parse_while((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("type")))) {
  return f_parse_type((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("match")))) {
  return f_parse_match((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("quarantined")))) {
  return f_parse_block((const Value[]){v_toks, v_i, on_str("quar")});
  } else {
  if (on_truthy(on_eq(v_k, on_str("privileged")))) {
  return f_parse_block((const Value[]){v_toks, v_i, on_str("priv")});
  } else {
  if (on_truthy(on_eq(v_k, on_str("commit")))) {
  return f_parse_block((const Value[]){v_toks, v_i, on_str("commit")});
  } else {
  if (on_truthy(on_eq(v_k, on_str("using")))) {
  return f_parse_using((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0)});
  } else {
  return f_parse_stmt_expr((const Value[]){v_toks, v_i});
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_let(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_name = f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))});
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(3))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Let", (Value[]){v_name, v_e}, 2), v_ps}, 2);
  }
  }
  return on_unit();
}
Value f_parse_import(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_import_tail((const Value[]){v_toks, on_add(v_i, on_int(1)), f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))})});
  return on_unit();
}
Value f_parse_import_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str(".")))) {
  return f_parse_import_tail((const Value[]){v_toks, on_add(v_i, on_int(2)), on_add(on_add(v_acc, on_str("/")), f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(2))}))});
  } else {
  return on_enumv("PR", (Value[]){on_enumv("Import", (Value[]){v_acc}, 1), on_add(v_i, on_int(1))}, 2);
  }
  return on_unit();
}
Value f_parse_block(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_kind = argv[2];
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_i, on_int(2)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_ss = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  if (on_truthy(on_eq(v_kind, on_str("quar")))) {
  return on_enumv("PR", (Value[]){on_enumv("Quar", (Value[]){v_ss}, 1), on_add(v_ps, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(v_kind, on_str("commit")))) {
  return on_enumv("PR", (Value[]){on_enumv("Commit", (Value[]){v_ss}, 1), on_add(v_ps, on_int(1))}, 2);
  } else {
  return on_enumv("PR", (Value[]){on_enumv("Priv", (Value[]){v_ss}, 1), on_add(v_ps, on_int(1))}, 2);
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_fn(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_name = f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))});
  { Value _m = f_parse_params((const Value[]){v_toks, on_add(v_i, on_int(3)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_ps = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_p, on_int(1)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_body = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("FnDef", (Value[]){v_name, v_ps, v_body, f_tok_line((const Value[]){v_toks, v_i})}, 4), on_add(v_p2, on_int(1))}, 2);
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_params(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(")")))) {
  return on_enumv("PR", (Value[]){v_acc, on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_parse_params((const Value[]){v_toks, on_add(v_i, on_int(1)), v_acc});
  } else {
  return f_parse_params((const Value[]){v_toks, on_add(v_i, on_int(1)), on_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return on_unit();
}
Value f_parse_return(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Ret", (Value[]){v_e}, 1), v_p}, 2);
  }
  }
  return on_unit();
}
Value f_parse_if(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_p, on_int(1)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_tb = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_p2, on_int(1))}), on_str("else")))) {
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_p2, on_int(3)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_eb = on_payload(_m, 0);
    Value v_p3 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("If", (Value[]){v_c, v_tb, v_eb}, 3), on_add(v_p3, on_int(1))}, 2);
  }
  }
  } else {
  return on_enumv("PR", (Value[]){on_enumv("If", (Value[]){v_c, v_tb, on_list(0, 0)}, 3), on_add(v_p2, on_int(1))}, 2);
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_while(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_p, on_int(1)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_wb = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("While", (Value[]){v_c, v_wb}, 2), on_add(v_p2, on_int(1))}, 2);
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_type(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_variants((const Value[]){v_toks, f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_add(v_i, on_int(3)), on_list(0, 0), on_list(0, 0), f_tok_line((const Value[]){v_toks, v_i})});
  return on_unit();
}
Value f_parse_variants(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  Value v_vnames = argv[3];
  Value v_ptypess = argv[4];
  Value v_ln = argv[5];
  Value v_vname = f_tok_val((const Value[]){v_toks, v_i});
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str("(")))) {
  { Value _m = f_count_ptypes((const Value[]){v_toks, on_add(v_i, on_int(2)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_pl = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_p}), on_str("|")))) {
  return f_parse_variants((const Value[]){v_toks, v_tname, on_add(v_p, on_int(1)), on_append(v_vnames, v_vname), on_append(v_ptypess, v_pl), v_ln});
  } else {
  return on_enumv("PR", (Value[]){on_enumv("TypeDecl", (Value[]){v_tname, on_append(v_vnames, v_vname), on_append(v_ptypess, v_pl), v_ln}, 4), v_p}, 2);
  }
  }
  }
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str("|")))) {
  return f_parse_variants((const Value[]){v_toks, v_tname, on_add(v_i, on_int(2)), on_append(v_vnames, v_vname), on_append(v_ptypess, on_list(0, 0)), v_ln});
  } else {
  return on_enumv("PR", (Value[]){on_enumv("TypeDecl", (Value[]){v_tname, on_append(v_vnames, v_vname), on_append(v_ptypess, on_list(0, 0)), v_ln}, 4), on_add(v_i, on_int(1))}, 2);
  }
  }
  return on_unit();
}
Value f_count_ptypes(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(")")))) {
  return on_enumv("PR", (Value[]){v_acc, on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_count_ptypes((const Value[]){v_toks, on_add(v_i, on_int(1)), v_acc});
  } else {
  return f_count_ptypes((const Value[]){v_toks, on_add(v_i, on_int(1)), on_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return on_unit();
}
Value f_parse_match(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  { Value _m = f_parse_arms((const Value[]){v_toks, on_add(v_p, on_int(1)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_arms = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Match", (Value[]){v_scrut, v_arms, f_tok_line((const Value[]){v_toks, v_i})}, 3), on_add(v_p2, on_int(1))}, 2);
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_arms(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("}")))) {
  return on_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  { Value _m = f_parse_arm((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_arm = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_arms((const Value[]){v_toks, v_p, on_append(v_acc, v_arm)});
  }
  }
  }
  return on_unit();
}
Value f_parse_arm(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_pname = f_tok_val((const Value[]){v_toks, v_i});
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str("(")))) {
  { Value _m = f_parse_binds((const Value[]){v_toks, on_add(v_i, on_int(2)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_binds = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_p, on_int(2)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_body = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_rec((const char*[]){"pname", "binds", "body"}, (Value[]){v_pname, v_binds, v_body}, 3), on_add(v_p2, on_int(1))}, 2);
  }
  }
  }
  }
  } else {
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_i, on_int(3)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_body = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_rec((const char*[]){"pname", "binds", "body"}, (Value[]){v_pname, on_list(0, 0), v_body}, 3), on_add(v_p2, on_int(1))}, 2);
  }
  }
  }
  return on_unit();
}
Value f_parse_binds(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(")")))) {
  return on_enumv("PR", (Value[]){v_acc, on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_parse_binds((const Value[]){v_toks, on_add(v_i, on_int(1)), v_acc});
  } else {
  return f_parse_binds((const Value[]){v_toks, on_add(v_i, on_int(1)), on_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return on_unit();
}
Value f_parse_using(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_caps = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("{")))) {
  { Value _m = f_parse_seq((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_bd = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Using", (Value[]){v_caps, v_bd}, 2), on_add(v_p, on_int(1))}, 2);
  }
  }
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_parse_using((const Value[]){v_toks, on_add(v_i, on_int(1)), v_caps});
  } else {
  return f_parse_using((const Value[]){v_toks, on_add(v_i, on_int(1)), on_append(v_caps, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return on_unit();
}
Value f_parse_allow(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_acc2 = on_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}));
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str(",")))) {
  return f_parse_allow((const Value[]){v_toks, on_add(v_i, on_int(2)), v_acc2});
  } else {
  return on_enumv("PR", (Value[]){on_enumv("Allow", (Value[]){v_acc2}, 1), on_add(v_i, on_int(1))}, 2);
  }
  return on_unit();
}
Value f_parse_grant(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_grant_entries((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0), on_list(0, 0), f_tok_line((const Value[]){v_toks, v_i})});
  return on_unit();
}
Value f_parse_grant_entries(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_mods = argv[3];
  Value v_ln = argv[4];
  Value v_nm = f_tok_val((const Value[]){v_toks, v_i});
  { Value _m = f_scan_mods((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_ms = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  Value v_names2 = on_append(v_names, v_nm);
  Value v_mods2 = on_append(v_mods, v_ms);
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_p}), on_str(",")))) {
  return f_parse_grant_entries((const Value[]){v_toks, on_add(v_p, on_int(1)), v_names2, v_mods2, v_ln});
  } else {
  return on_enumv("PR", (Value[]){on_enumv("Grant", (Value[]){v_names2, v_mods2, v_ln}, 3), v_p}, 2);
  }
  }
  }
  return on_unit();
}
Value f_scan_mods(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_v = f_tok_val((const Value[]){v_toks, v_i});
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_v, on_str("input"))) || on_truthy(on_eq(v_v, on_str("trusted"))))) || on_truthy(on_eq(v_v, on_str("irreversible"))))) || on_truthy(on_eq(v_v, on_str("reversible")))))) {
  return f_scan_mods((const Value[]){v_toks, on_add(v_i, on_int(1)), on_append(v_acc, v_v)});
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(v_v, on_str("cost"))) || on_truthy(on_eq(v_v, on_str("confidence")))))) {
  return f_scan_mods((const Value[]){v_toks, on_add(v_i, on_int(2)), on_append(on_append(v_acc, v_v), f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}))});
  } else {
  if (on_truthy(on_eq(v_v, on_str(":")))) {
  return f_scan_mods((const Value[]){v_toks, on_add(v_i, on_int(2)), on_append(on_append(v_acc, on_str(":kind")), f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}))});
  } else {
  return on_enumv("PR", (Value[]){v_acc, v_i}, 2);
  }
  }
  }
  return on_unit();
}
Value f_parse_stmt_expr(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_p}), on_str("=")))) {
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_p, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_rhs = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Asgn", (Value[]){f_var_name((const Value[]){v_e}), v_rhs}, 2), v_p2}, 2);
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_e, v_p}, 2);
  }
  }
  }
  return on_unit();
}
Value f_var_name(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return v_nm;
  }
  else if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_b = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_b = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_b = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_b = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_s = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fn2 = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_b = on_payload(_m, 2);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_x = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_str("");
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_str("");
  }
  }
  return on_unit();
}
Value f_parse_expr(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_or((const Value[]){v_toks, v_i});
  return on_unit();
}
Value f_parse_or(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_and((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_l = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_or_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return on_unit();
}
Value f_parse_or_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("or")))) {
  { Value _m = f_parse_and((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_r = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_or_tail((const Value[]){v_toks, v_p, on_enumv("Bin", (Value[]){on_str("or"), v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return on_unit();
}
Value f_parse_and(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_cmp((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_l = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_and_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return on_unit();
}
Value f_parse_and_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("and")))) {
  { Value _m = f_parse_cmp((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_r = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_and_tail((const Value[]){v_toks, v_p, on_enumv("Bin", (Value[]){on_str("and"), v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return on_unit();
}
Value f_is_cmp(const Value *argv) {
  (void)argv;
  Value v_op = argv[0];
  return on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("=="))) || on_truthy(on_eq(v_op, on_str("!="))))) || on_truthy(on_eq(v_op, on_str("<"))))) || on_truthy(on_eq(v_op, on_str(">"))))) || on_truthy(on_eq(v_op, on_str("<="))))) || on_truthy(on_eq(v_op, on_str(">="))));
  return on_unit();
}
Value f_parse_cmp(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_add((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_l = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  if (on_truthy(f_is_cmp((const Value[]){f_tok_val((const Value[]){v_toks, v_p})}))) {
  { Value _m = f_parse_add((const Value[]){v_toks, on_add(v_p, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_r = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Bin", (Value[]){f_tok_val((const Value[]){v_toks, v_p}), v_l, v_r, f_tok_line((const Value[]){v_toks, v_p})}, 4), v_p2}, 2);
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_l, v_p}, 2);
  }
  }
  }
  return on_unit();
}
Value f_parse_add(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_mul((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_l = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_add_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return on_unit();
}
Value f_parse_add_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  Value v_op = f_tok_val((const Value[]){v_toks, v_i});
  if (on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("+"))) || on_truthy(on_eq(v_op, on_str("-")))))) {
  { Value _m = f_parse_mul((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_r = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_add_tail((const Value[]){v_toks, v_p, on_enumv("Bin", (Value[]){v_op, v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return on_unit();
}
Value f_parse_mul(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_postfix((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_l = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_mul_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return on_unit();
}
Value f_parse_postfix(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_atom((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_node = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_postfix_tail((const Value[]){v_toks, v_p, v_node});
  }
  }
  return on_unit();
}
Value f_parse_postfix_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_node = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(".")))) {
  return f_parse_postfix_tail((const Value[]){v_toks, on_add(v_i, on_int(2)), on_enumv("FieldAcc", (Value[]){v_node, f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), f_tok_line((const Value[]){v_toks, v_i})}, 3)});
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("[")))) {
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_idx = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_postfix_tail((const Value[]){v_toks, on_add(v_p, on_int(1)), on_enumv("IndexAcc", (Value[]){v_node, v_idx, f_tok_line((const Value[]){v_toks, v_i})}, 3)});
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_node, v_i}, 2);
  }
  }
  return on_unit();
}
Value f_parse_mul_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  if (on_truthy(on_bool(on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("*"))) || on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("/")))))) {
  Value v_op = f_tok_val((const Value[]){v_toks, v_i});
  { Value _m = f_parse_postfix((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_r = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_mul_tail((const Value[]){v_toks, v_p, on_enumv("Bin", (Value[]){v_op, v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return on_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return on_unit();
}
Value f_parse_atom(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_k = f_tok_kind((const Value[]){v_toks, v_i});
  Value v_v = f_tok_val((const Value[]){v_toks, v_i});
  if (on_truthy(on_eq(v_k, on_str("STR")))) {
  return on_enumv("PR", (Value[]){on_enumv("StrLit", (Value[]){v_v}, 1), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(v_k, on_str("INT")))) {
  return on_enumv("PR", (Value[]){on_enumv("IntLit", (Value[]){v_v}, 1), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(v_v, on_str("true"))) || on_truthy(on_eq(v_v, on_str("false")))))) {
  return on_enumv("PR", (Value[]){on_enumv("BoolLit", (Value[]){v_v}, 1), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(v_v, on_str("-")))) {
  { Value _m = f_parse_atom((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Bin", (Value[]){on_str("-"), on_enumv("IntLit", (Value[]){on_str("0")}, 1), v_e, f_tok_line((const Value[]){v_toks, v_i})}, 4), v_p}, 2);
  }
  }
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(v_v, on_str("map"))) && on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str("{")))))) {
  return f_parse_map((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_v, on_str("[")))) {
  return f_parse_list((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_v, on_str("{")))) {
  return f_parse_record((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_v, on_str("(")))) {
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){v_e, on_add(v_p, on_int(1))}, 2);
  }
  }
  } else {
  if (on_truthy(on_eq(v_v, on_str("fetch")))) {
  return f_parse_fetch((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_v, on_str("extract")))) {
  return f_parse_extract((const Value[]){v_toks, v_i});
  } else {
  if (on_truthy(on_eq(v_k, on_str("DEC")))) {
  return on_enumv("PR", (Value[]){on_enumv("DecLit", (Value[]){v_v}, 1), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(v_k, on_str("STR")))) {
  return on_enumv("PR", (Value[]){on_enumv("StrLit", (Value[]){v_v}, 1), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(1))}), on_str("(")))) {
  return f_parse_call((const Value[]){v_toks, v_i});
  } else {
  return on_enumv("PR", (Value[]){on_enumv("VarRef", (Value[]){v_v}, 1), on_add(v_i, on_int(1))}, 2);
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_list(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_list_elems((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0)});
  return on_unit();
}
Value f_parse_list_elems(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("]")))) {
  return on_enumv("PR", (Value[]){on_enumv("ListLit", (Value[]){v_acc}, 1), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_parse_list_elems((const Value[]){v_toks, on_add(v_i, on_int(1)), v_acc});
  } else {
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_list_elems((const Value[]){v_toks, v_p, on_append(v_acc, v_e)});
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_map(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_map_entries((const Value[]){v_toks, on_add(v_i, on_int(2)), on_list(0, 0), on_list(0, 0)});
  return on_unit();
}
Value f_parse_map_entries(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_ks = argv[2];
  Value v_vs = argv[3];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("}")))) {
  return on_enumv("PR", (Value[]){on_enumv("MapLit", (Value[]){v_ks, v_vs}, 2), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_parse_map_entries((const Value[]){v_toks, on_add(v_i, on_int(1)), v_ks, v_vs});
  } else {
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_kk = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_p, on_int(1))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_vv = on_payload(_m, 0);
    Value v_p2 = on_payload(_m, 1);
  return f_parse_map_entries((const Value[]){v_toks, v_p2, on_append(v_ks, v_kk), on_append(v_vs, v_vv)});
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_record(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_rec_fields((const Value[]){v_toks, on_add(v_i, on_int(1)), on_list(0, 0), on_list(0, 0)});
  return on_unit();
}
Value f_parse_rec_fields(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_vals = argv[3];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str("}")))) {
  return on_enumv("PR", (Value[]){on_enumv("RecLit", (Value[]){v_names, v_vals}, 2), on_add(v_i, on_int(1))}, 2);
  } else {
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(",")))) {
  return f_parse_rec_fields((const Value[]){v_toks, on_add(v_i, on_int(1)), v_names, v_vals});
  } else {
  Value v_fname = f_tok_val((const Value[]){v_toks, v_i});
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(2))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_v = on_payload(_m, 0);
    Value v_p = on_payload(_m, 1);
  return f_parse_rec_fields((const Value[]){v_toks, v_p, on_append(v_names, v_fname), on_append(v_vals, v_v)});
  }
  }
  }
  }
  return on_unit();
}
Value f_parse_fetch(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return on_enumv("PR", (Value[]){on_enumv("Fetch", (Value[]){f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(2))})}, 1), on_add(v_i, on_int(4))}, 2);
  return on_unit();
}
Value f_parse_extract(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_ty = f_tok_val((const Value[]){v_toks, on_add(v_i, on_int(2))});
  { Value _m = f_parse_expr((const Value[]){v_toks, on_add(v_i, on_int(5))});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, on_add(v_ps, on_int(1))}), on_str("confidence")))) {
  return on_enumv("PR", (Value[]){on_enumv("Extract", (Value[]){v_ty, v_e, f_tok_val((const Value[]){v_toks, on_add(v_ps, on_int(2))})}, 3), on_add(v_ps, on_int(3))}, 2);
  } else {
  return on_enumv("PR", (Value[]){on_enumv("Extract", (Value[]){v_ty, v_e, on_str("100")}, 3), on_add(v_ps, on_int(1))}, 2);
  }
  }
  }
  return on_unit();
}
Value f_parse_call(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_args((const Value[]){v_toks, on_add(v_i, on_int(2)), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_ar = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  return on_enumv("PR", (Value[]){on_enumv("Call", (Value[]){f_tok_val((const Value[]){v_toks, v_i}), v_ar, f_tok_line((const Value[]){v_toks, v_i})}, 3), v_ps}, 2);
  }
  }
  return on_unit();
}
Value f_parse_args(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_i}), on_str(")")))) {
  return on_enumv("PR", (Value[]){v_acc, on_add(v_i, on_int(1))}, 2);
  } else {
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(on_enum_tag(_m), "PR") == 0) {
    Value v_e = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
  if (on_truthy(on_eq(f_tok_val((const Value[]){v_toks, v_ps}), on_str(",")))) {
  return f_parse_args((const Value[]){v_toks, on_add(v_ps, on_int(1)), on_append(v_acc, v_e)});
  } else {
  return f_parse_args((const Value[]){v_toks, v_ps, on_append(v_acc, v_e)});
  }
  }
  }
  }
  return on_unit();
}
Value f_render(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return on_add(on_add(on_str("Prog["), f_render_list((const Value[]){v_ss, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("Let("), v_nm), on_str(",")), f_render((const Value[]){v_e})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_add(on_add(on_str("Quar["), f_render_list((const Value[]){v_bd, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_add(on_add(on_str("Priv["), f_render_list((const Value[]){v_bd, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_add(on_add(on_str("Commit["), f_render_list((const Value[]){v_bd, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return on_add(on_add(on_str("Using["), f_render_list((const Value[]){v_bd, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return on_add(on_add(on_str("Fetch("), v_src), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_add(on_add(on_add(on_add(on_str("Extract("), v_ty), on_str(",")), f_render((const Value[]){v_e})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("Call("), v_nm), on_str(",")), f_render_list((const Value[]){v_ar, on_int(0)})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return on_add(on_add(on_str("Var("), v_nm), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_add(on_add(on_str("Int("), v_v), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_add(on_add(on_str("Dec("), v_v), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("Fn("), v_fname), on_str(",[")), f_join_strs((const Value[]){v_ps, on_int(0)})), on_str("],[")), f_render_list((const Value[]){v_body, on_int(0)})), on_str("])"));
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return on_add(on_add(on_str("Ret("), f_render((const Value[]){v_e})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("If("), f_render((const Value[]){v_c})), on_str(",[")), f_render_list((const Value[]){v_tb, on_int(0)})), on_str("],[")), f_render_list((const Value[]){v_eb, on_int(0)})), on_str("])"));
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("While("), f_render((const Value[]){v_c})), on_str(",[")), f_render_list((const Value[]){v_wb, on_int(0)})), on_str("])"));
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("Asgn("), v_nm), on_str(",")), f_render((const Value[]){v_e})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("Bin("), v_op), on_str(",")), f_render((const Value[]){v_l})), on_str(",")), f_render((const Value[]){v_r})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return on_add(on_add(on_str("Rec["), f_join_strs((const Value[]){v_fnames, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("Field("), f_render((const Value[]){v_rec})), on_str(",")), v_fname), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_add(on_add(on_str("Map["), f_render_list((const Value[]){v_vexprs, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("Index("), f_render((const Value[]){v_cont})), on_str(",")), f_render((const Value[]){v_idx})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return on_add(on_add(on_str("List["), f_render_list((const Value[]){v_elems, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_add(on_add(on_add(on_add(on_str("Type("), v_tname), on_str(",[")), f_join_strs((const Value[]){v_vnames, on_int(0)})), on_str("])"));
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("Match("), f_render((const Value[]){v_scrut})), on_str(",")), f_int_to_str((const Value[]){on_len(v_arms)})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_add(on_add(on_str("Import("), v_mname), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_add(on_add(on_str("Grant["), f_join_strs((const Value[]){v_names, on_int(0)})), on_str("]"));
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_add(on_add(on_str("Str("), v_sv), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_add(on_add(on_str("Bool("), v_bv), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_add(on_add(on_str("Budget("), v_n), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_add(on_add(on_str("Allow["), f_join_strs((const Value[]){v_kinds, on_int(0)})), on_str("]"));
  }
  }
  return on_unit();
}
Value f_int_to_str(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  return on_add(on_str(""), v_n);
  return on_unit();
}
Value f_render_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(f_render((const Value[]){on_index(v_xs, v_i)}), f_render_list((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  } else {
  return on_add(on_add(on_str(","), f_render((const Value[]){on_index(v_xs, v_i)})), f_render_list((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  }
  }
  return on_unit();
}
Value f_join_strs(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(on_index(v_xs, v_i), f_join_strs((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  } else {
  return on_add(on_add(on_str(","), on_index(v_xs, v_i)), f_join_strs((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  }
  }
  return on_unit();
}
Value f_c_escape(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_s)))) {
  return v_acc;
  } else {
  Value v_c = on_substring(v_s, v_i, on_add(v_i, on_int(1)));
  if (on_truthy(on_eq(v_c, on_str("\"")))) {
  return f_c_escape((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(v_acc, on_str("\\\""))});
  } else {
  if (on_truthy(on_eq(v_c, on_str("\\")))) {
  return f_c_escape((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(v_acc, on_str("\\\\"))});
  } else {
  if (on_truthy(on_eq(v_c, on_str("\n")))) {
  return f_c_escape((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(v_acc, on_str("\\n"))});
  } else {
  return f_c_escape((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(v_acc, v_c)});
  }
  }
  }
  }
  return on_unit();
}
Value f_cstr(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return on_add(on_add(on_str("\""), f_c_escape((const Value[]){v_s, on_int(0), on_str("")})), on_str("\""));
  return on_unit();
}
Value f_int_str(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  return on_add(on_str(""), v_n);
  return on_unit();
}
Value f_is_variant(const Value *argv) {
  (void)argv;
  Value v_name = argv[0];
  Value v_c = on_substring(v_name, on_int(0), on_int(1));
  return on_bool(on_truthy(on_ge(v_c, on_str("A"))) && on_truthy(on_le(v_c, on_str("Z"))));
  return on_unit();
}
Value f_mods_is_sink(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  return on_bool(on_truthy(on_eq(f_includes((const Value[]){v_mods, on_str("trusted")}), on_bool(0))) && on_truthy(on_eq(f_includes((const Value[]){v_mods, on_str("input")}), on_bool(0))));
  return on_unit();
}
Value f_add_sinks(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_names)))) {
  return v_acc;
  } else {
  if (on_truthy(f_mods_is_sink((const Value[]){on_index(v_mods, v_j)}))) {
  return f_add_sinks((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), on_append(v_acc, on_index(v_names, v_j))});
  } else {
  return f_add_sinks((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_collect_sinks(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return f_collect_sinks((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_sinks((const Value[]){v_names, v_mods, on_int(0), v_acc})});
  }
  else {
  return f_collect_sinks((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_all_nullary(const Value *argv) {
  (void)argv;
  Value v_ptypess = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_ptypess)))) {
  return on_bool(1);
  } else {
  if (on_truthy(on_eq(on_len(on_index(v_ptypess, v_i)), on_int(0)))) {
  return f_all_nullary((const Value[]){v_ptypess, on_add(v_i, on_int(1))});
  } else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_quoted_join(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(f_cstr((const Value[]){on_index(v_xs, v_i)}), f_quoted_join((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  } else {
  return on_add(on_add(on_str(", "), f_cstr((const Value[]){on_index(v_xs, v_i)})), f_quoted_join((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  }
  }
  return on_unit();
}
Value f_emit_domains(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  if (on_truthy(f_all_nullary((const Value[]){v_ptypes, on_int(0)}))) {
  return f_emit_domains((const Value[]){v_ss, on_add(v_i, on_int(1)), on_add(on_add(on_add(on_add(on_add(v_acc, on_str("static const char *const ")), v_tname), on_str("_domain[] = { ")), f_quoted_join((const Value[]){v_vnames, on_int(0)})), on_str(" };\n"))});
  } else {
  return f_emit_domains((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  else {
  return f_emit_domains((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_has_type(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_bool(0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_vn = on_payload(_m, 1);
    Value v_pt = on_payload(_m, 2);
  if (on_truthy(on_eq(v_t, v_tname))) {
  return on_bool(1);
  } else {
  return f_has_type((const Value[]){v_ss, v_tname, on_add(v_i, on_int(1))});
  }
  }
  else {
  return f_has_type((const Value[]){v_ss, v_tname, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_get_vnames(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_list(0, 0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_vn = on_payload(_m, 1);
    Value v_pt = on_payload(_m, 2);
  if (on_truthy(on_eq(v_t, v_tname))) {
  return v_vn;
  } else {
  return f_get_vnames((const Value[]){v_ss, v_tname, on_add(v_i, on_int(1))});
  }
  }
  else {
  return f_get_vnames((const Value[]){v_ss, v_tname, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_get_ptypes(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_list(0, 0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_vn = on_payload(_m, 1);
    Value v_pt = on_payload(_m, 2);
  if (on_truthy(on_eq(v_t, v_tname))) {
  return v_pt;
  } else {
  return f_get_ptypes((const Value[]){v_ss, v_tname, on_add(v_i, on_int(1))});
  }
  }
  else {
  return f_get_ptypes((const Value[]){v_ss, v_tname, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_is_closed(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_seen = argv[2];
  if (on_truthy(f_includes((const Value[]){v_seen, v_tname}))) {
  return on_bool(1);
  } else {
  if (on_truthy(f_has_type((const Value[]){v_ss, v_tname, on_int(0)}))) {
  return f_variants_closed((const Value[]){v_ss, f_get_ptypes((const Value[]){v_ss, v_tname, on_int(0)}), on_int(0), on_append(v_seen, v_tname)});
  } else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_variants_closed(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_ptypess = argv[1];
  Value v_i = argv[2];
  Value v_seen = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ptypess)))) {
  return on_bool(1);
  } else {
  if (on_truthy(f_payloads_closed((const Value[]){v_ss, on_index(v_ptypess, v_i), on_int(0), v_seen}))) {
  return f_variants_closed((const Value[]){v_ss, v_ptypess, on_add(v_i, on_int(1)), v_seen});
  } else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_payloads_closed(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_pl = argv[1];
  Value v_j = argv[2];
  Value v_seen = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_pl)))) {
  return on_bool(1);
  } else {
  if (on_truthy(f_is_closed((const Value[]){v_ss, on_index(v_pl, v_j), v_seen}))) {
  return f_payloads_closed((const Value[]){v_ss, v_pl, on_add(v_j, on_int(1)), v_seen});
  } else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_payload_roots(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  if (on_truthy(f_all_nullary((const Value[]){v_ptypes, on_int(0)}))) {
  return f_payload_roots((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  } else {
  if (on_truthy(f_is_closed((const Value[]){v_ss, v_tname, on_list(0, 0)}))) {
  return f_payload_roots((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, v_tname)});
  } else {
  return f_payload_roots((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  else {
  return f_payload_roots((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_desc_set(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  if (on_truthy(f_all_nullary((const Value[]){v_ptypes, on_int(0)}))) {
  return f_desc_set((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  } else {
  if (on_truthy(f_is_closed((const Value[]){v_ss, v_tname, on_list(0, 0)}))) {
  return f_desc_set((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_closure((const Value[]){v_ss, v_tname, v_acc})});
  } else {
  return f_desc_set((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  else {
  return f_desc_set((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_add_closure(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_set = argv[2];
  if (on_truthy(f_includes((const Value[]){v_set, v_tname}))) {
  return v_set;
  } else {
  return f_add_variants((const Value[]){v_ss, f_get_ptypes((const Value[]){v_ss, v_tname, on_int(0)}), on_int(0), on_append(v_set, v_tname)});
  }
  return on_unit();
}
Value f_add_variants(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_ptypess = argv[1];
  Value v_i = argv[2];
  Value v_set = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ptypess)))) {
  return v_set;
  } else {
  return f_add_variants((const Value[]){v_ss, v_ptypess, on_add(v_i, on_int(1)), f_add_payloads((const Value[]){v_ss, on_index(v_ptypess, v_i), on_int(0), v_set})});
  }
  return on_unit();
}
Value f_add_payloads(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_pl = argv[1];
  Value v_j = argv[2];
  Value v_set = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_pl)))) {
  return v_set;
  } else {
  return f_add_payloads((const Value[]){v_ss, v_pl, on_add(v_j, on_int(1)), f_add_closure((const Value[]){v_ss, on_index(v_pl, v_j), v_set})});
  }
  return on_unit();
}
Value f_emit_fwds(const Value *argv) {
  (void)argv;
  Value v_set = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_set)))) {
  return on_str("");
  } else {
  return on_add(on_add(on_add(on_str("static const OnType "), on_index(v_set, v_i)), on_str("_type;\n")), f_emit_fwds((const Value[]){v_set, on_add(v_i, on_int(1))}));
  }
  return on_unit();
}
Value f_ptype_refs(const Value *argv) {
  (void)argv;
  Value v_pl = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_pl)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(on_add(on_add(on_str("&"), on_index(v_pl, v_i)), on_str("_type")), f_ptype_refs((const Value[]){v_pl, on_add(v_i, on_int(1))}));
  } else {
  return on_add(on_add(on_add(on_str(", &"), on_index(v_pl, v_i)), on_str("_type")), f_ptype_refs((const Value[]){v_pl, on_add(v_i, on_int(1))}));
  }
  }
  return on_unit();
}
Value f_arg_arrays(const Value *argv) {
  (void)argv;
  Value v_tname = argv[0];
  Value v_vnames = argv[1];
  Value v_ptypess = argv[2];
  Value v_i = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_vnames)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(on_len(on_index(v_ptypess, v_i)), on_int(0)))) {
  return f_arg_arrays((const Value[]){v_tname, v_vnames, v_ptypess, on_add(v_i, on_int(1))});
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_str("static const OnType *const "), v_tname), on_str("_")), on_index(v_vnames, v_i)), on_str("_args[] = { ")), f_ptype_refs((const Value[]){on_index(v_ptypess, v_i), on_int(0)})), on_str(" };\n")), f_arg_arrays((const Value[]){v_tname, v_vnames, v_ptypess, on_add(v_i, on_int(1))}));
  }
  }
  return on_unit();
}
Value f_variant_rows(const Value *argv) {
  (void)argv;
  Value v_tname = argv[0];
  Value v_vnames = argv[1];
  Value v_ptypess = argv[2];
  Value v_i = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_vnames)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(on_len(on_index(v_ptypess, v_i)), on_int(0)))) {
  return on_add(on_add(on_add(on_str("{ "), f_cstr((const Value[]){on_index(v_vnames, v_i)})), on_str(", 0, 0 }, ")), f_variant_rows((const Value[]){v_tname, v_vnames, v_ptypess, on_add(v_i, on_int(1))}));
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_str("{ "), f_cstr((const Value[]){on_index(v_vnames, v_i)})), on_str(", ")), f_int_str((const Value[]){on_len(on_index(v_ptypess, v_i))})), on_str(", ")), v_tname), on_str("_")), on_index(v_vnames, v_i)), on_str("_args }, ")), f_variant_rows((const Value[]){v_tname, v_vnames, v_ptypess, on_add(v_i, on_int(1))}));
  }
  }
  return on_unit();
}
Value f_emit_descs(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_set = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_set)))) {
  return on_str("");
  } else {
  Value v_tname = on_index(v_set, v_i);
  Value v_vnames = f_get_vnames((const Value[]){v_ss, v_tname, on_int(0)});
  Value v_ptypess = f_get_ptypes((const Value[]){v_ss, v_tname, on_int(0)});
  return on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(f_arg_arrays((const Value[]){v_tname, v_vnames, v_ptypess, on_int(0)}), on_str("static const OnVariant ")), v_tname), on_str("_vs[] = { ")), f_variant_rows((const Value[]){v_tname, v_vnames, v_ptypess, on_int(0)})), on_str("};\n")), on_str("static const OnType ")), v_tname), on_str("_type = { ")), f_int_str((const Value[]){on_len(v_vnames)})), on_str(", ")), v_tname), on_str("_vs };\n")), f_emit_descs((const Value[]){v_ss, v_set, on_add(v_i, on_int(1))}));
  }
  return on_unit();
}
Value f_c_binop(const Value *argv) {
  (void)argv;
  Value v_op = argv[0];
  if (on_truthy(on_eq(v_op, on_str("+")))) {
  return on_str("on_add");
  } else {
  if (on_truthy(on_eq(v_op, on_str("-")))) {
  return on_str("on_sub");
  } else {
  if (on_truthy(on_eq(v_op, on_str("*")))) {
  return on_str("on_mul");
  } else {
  if (on_truthy(on_eq(v_op, on_str("/")))) {
  return on_str("on_div");
  } else {
  if (on_truthy(on_eq(v_op, on_str("==")))) {
  return on_str("on_eq");
  } else {
  if (on_truthy(on_eq(v_op, on_str("!=")))) {
  return on_str("on_ne");
  } else {
  if (on_truthy(on_eq(v_op, on_str("<")))) {
  return on_str("on_lt");
  } else {
  if (on_truthy(on_eq(v_op, on_str("<=")))) {
  return on_str("on_le");
  } else {
  if (on_truthy(on_eq(v_op, on_str(">")))) {
  return on_str("on_gt");
  } else {
  if (on_truthy(on_eq(v_op, on_str(">=")))) {
  return on_str("on_ge");
  } else {
  return on_str("on_add");
  }
  }
  }
  }
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_dec_pad4(const Value *argv) {
  (void)argv;
  Value v_fp = argv[0];
  if (on_truthy(on_ge(on_len(v_fp), on_int(4)))) {
  return on_substring(v_fp, on_int(0), on_int(4));
  } else {
  return f_dec_pad4((const Value[]){on_add(v_fp, on_str("0"))});
  }
  return on_unit();
}
Value f_dec_strip0(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  if (on_truthy(on_le(on_len(v_s), on_int(1)))) {
  return v_s;
  } else {
  if (on_truthy(on_eq(f_char_at((const Value[]){v_s, on_int(0)}), on_str("0")))) {
  return f_dec_strip0((const Value[]){on_substring(v_s, on_int(1), on_len(v_s))});
  } else {
  return v_s;
  }
  }
  return on_unit();
}
Value f_dec_scaled(const Value *argv) {
  (void)argv;
  Value v_v = argv[0];
  Value v_dot = on_index_of(v_v, on_str("."));
  return f_dec_strip0((const Value[]){on_add(on_substring(v_v, on_int(0), v_dot), f_dec_pad4((const Value[]){on_substring(v_v, on_add(v_dot, on_int(1)), on_len(v_v))}))});
  return on_unit();
}
Value f_gen_expr(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cx = argv[1];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_add(on_add(on_str("on_int("), v_v), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_add(on_add(on_str("on_dec("), f_dec_scaled((const Value[]){v_v})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_add(on_add(on_str("on_str("), f_cstr((const Value[]){v_sv})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  if (on_truthy(on_eq(v_bv, on_str("true")))) {
  return on_str("on_bool(1)");
  } else {
  return on_str("on_bool(0)");
  }
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  if (on_truthy(f_is_variant((const Value[]){v_nm}))) {
  return on_add(on_add(on_str("on_enum("), f_cstr((const Value[]){v_nm})), on_str(")"));
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_cx, "fns"), v_nm}))) {
  return on_add(on_add(on_add(on_add(on_str("on_fn("), f_cstr((const Value[]){v_nm})), on_str(", (void*)f_")), v_nm), on_str(")"));
  } else {
  return on_add(on_str("v_"), v_nm);
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  if (on_truthy(on_eq(v_op, on_str("and")))) {
  return on_add(on_add(on_add(on_add(on_str("on_bool(on_truthy("), f_gen_expr((const Value[]){v_l, v_cx})), on_str(") && on_truthy(")), f_gen_expr((const Value[]){v_r, v_cx})), on_str("))"));
  } else {
  if (on_truthy(on_eq(v_op, on_str("or")))) {
  return on_add(on_add(on_add(on_add(on_str("on_bool(on_truthy("), f_gen_expr((const Value[]){v_l, v_cx})), on_str(") || on_truthy(")), f_gen_expr((const Value[]){v_r, v_cx})), on_str("))"));
  } else {
  return on_add(on_add(on_add(on_add(on_add(f_c_binop((const Value[]){v_op}), on_str("(")), f_gen_expr((const Value[]){v_l, v_cx})), on_str(", ")), f_gen_expr((const Value[]){v_r, v_cx})), on_str(")"));
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  if (on_truthy(f_is_variant((const Value[]){v_nm}))) {
  if (on_truthy(on_eq(on_len(v_ar), on_int(0)))) {
  return on_add(on_add(on_str("on_enum("), f_cstr((const Value[]){v_nm})), on_str(")"));
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("on_enumv("), f_cstr((const Value[]){v_nm})), on_str(", (Value[]){")), f_gen_arglist((const Value[]){v_ar, on_int(0), v_cx})), on_str("}, ")), f_int_str((const Value[]){on_len(v_ar)})), on_str(")"));
  }
  } else {
  return f_gen_callexpr((const Value[]){v_nm, v_ar, v_cx});
  }
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  if (on_truthy(on_eq(on_len(v_fnames), on_int(0)))) {
  return on_str("on_rec(0, 0, 0)");
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("on_rec((const char*[]){"), f_quoted_join((const Value[]){v_fnames, on_int(0)})), on_str("}, (Value[]){")), f_gen_arglist((const Value[]){v_fvals, on_int(0), v_cx})), on_str("}, ")), f_int_str((const Value[]){on_len(v_fnames)})), on_str(")"));
  }
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("on_field("), f_gen_expr((const Value[]){v_rec, v_cx})), on_str(", ")), f_cstr((const Value[]){v_fname})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  if (on_truthy(on_eq(on_len(v_elems), on_int(0)))) {
  return on_str("on_list(0, 0)");
  } else {
  return on_add(on_add(on_add(on_add(on_str("on_list((Value[]){"), f_gen_arglist((const Value[]){v_elems, on_int(0), v_cx})), on_str("}, ")), f_int_str((const Value[]){on_len(v_elems)})), on_str(")"));
  }
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("on_index("), f_gen_expr((const Value[]){v_cont, v_cx})), on_str(", ")), f_gen_expr((const Value[]){v_idx, v_cx})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  if (on_truthy(on_eq(on_len(v_kexprs), on_int(0)))) {
  return on_str("on_map(0, 0, 0)");
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("on_map((Value[]){"), f_gen_arglist((const Value[]){v_kexprs, on_int(0), v_cx})), on_str("}, (Value[]){")), f_gen_arglist((const Value[]){v_vexprs, on_int(0), v_cx})), on_str("}, ")), f_int_str((const Value[]){on_len(v_kexprs)})), on_str(")"));
  }
  }
  else if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return on_add(on_add(on_str("on_fetch("), f_cstr((const Value[]){v_src})), on_str(")"));
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  if (on_truthy(f_includes((const Value[]){on_field(v_cx, "payload_types"), v_ty}))) {
  return on_add(on_add(on_add(on_add(on_str("on_extract_typed("), f_gen_expr((const Value[]){v_e, v_cx})), on_str(", &")), v_ty), on_str("_type)"));
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_str("on_extract("), f_gen_expr((const Value[]){v_e, v_cx})), on_str(", ")), v_ty), on_str("_domain, (int)(sizeof(")), v_ty), on_str("_domain)/sizeof(*")), v_ty), on_str("_domain)))"));
  }
  }
  else {
  return on_str("on_unit() /* expr Phase 2 */");
  }
  }
  return on_unit();
}
Value f_call_args(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_cx = argv[1];
  if (on_truthy(on_eq(on_len(v_ar), on_int(0)))) {
  return on_str("0");
  } else {
  return on_add(on_add(on_str("(const Value[]){"), f_gen_arglist((const Value[]){v_ar, on_int(0), v_cx})), on_str("}"));
  }
  return on_unit();
}
Value f_is_builtin_c(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  return on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_nm, on_str("len"))) || on_truthy(on_eq(v_nm, on_str("append"))))) || on_truthy(on_eq(v_nm, on_str("has_key"))))) || on_truthy(on_eq(v_nm, on_str("get_or"))))) || on_truthy(on_eq(v_nm, on_str("keys"))))) || on_truthy(on_eq(v_nm, on_str("values"))))) || on_truthy(on_eq(v_nm, on_str("substring"))))) || on_truthy(on_eq(v_nm, on_str("index_of"))))) || on_truthy(on_eq(v_nm, on_str("contains"))))) || on_truthy(on_eq(v_nm, on_str("starts_with"))))) || on_truthy(on_eq(v_nm, on_str("ends_with"))))) || on_truthy(on_eq(v_nm, on_str("to_upper"))))) || on_truthy(on_eq(v_nm, on_str("to_lower"))))) || on_truthy(on_eq(v_nm, on_str("trim"))))) || on_truthy(on_eq(v_nm, on_str("replace"))))) || on_truthy(on_eq(v_nm, on_str("split"))))) || on_truthy(on_eq(v_nm, on_str("loadSource"))))) || on_truthy(on_eq(v_nm, on_str("abs"))))) || on_truthy(on_eq(v_nm, on_str("min"))))) || on_truthy(on_eq(v_nm, on_str("max"))))) || on_truthy(on_eq(v_nm, on_str("mod"))))) || on_truthy(on_eq(v_nm, on_str("concat"))))) || on_truthy(on_eq(v_nm, on_str("writeFile"))))) || on_truthy(on_eq(v_nm, on_str("listDir"))))) || on_truthy(on_eq(v_nm, on_str("makeDir"))))) || on_truthy(on_eq(v_nm, on_str("fileExists"))))) || on_truthy(on_eq(v_nm, on_str("readPath"))))) || on_truthy(on_eq(v_nm, on_str("getEnv"))))) || on_truthy(on_eq(v_nm, on_str("runCmd"))))) || on_truthy(on_eq(v_nm, on_str("to_dec"))))) || on_truthy(on_eq(v_nm, on_str("to_int"))));
  return on_unit();
}
Value f_gen_callexpr(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_cx = argv[2];
  if (on_truthy(f_is_builtin_c((const Value[]){v_nm}))) {
  return on_add(on_add(on_add(on_add(on_str("on_"), v_nm), on_str("(")), f_gen_arglist((const Value[]){v_ar, on_int(0), v_cx})), on_str(")"));
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_cx, "fns"), v_nm}))) {
  return on_add(on_add(on_add(on_add(on_str("f_"), v_nm), on_str("(")), f_call_args((const Value[]){v_ar, v_cx})), on_str(")"));
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("on_call(v_"), v_nm), on_str(", ")), f_call_args((const Value[]){v_ar, v_cx})), on_str(", ")), f_int_str((const Value[]){on_len(v_ar)})), on_str(")"));
  }
  }
  return on_unit();
}
Value f_gen_arglist(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(f_gen_expr((const Value[]){on_index(v_ar, v_i), v_cx}), f_gen_arglist((const Value[]){v_ar, on_add(v_i, on_int(1)), v_cx}));
  } else {
  return on_add(on_add(on_str(", "), f_gen_expr((const Value[]){on_index(v_ar, v_i), v_cx})), f_gen_arglist((const Value[]){v_ar, on_add(v_i, on_int(1)), v_cx}));
  }
  }
  return on_unit();
}
Value f_gen_call_stmt(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_cx = argv[2];
  if (on_truthy(f_is_builtin_c((const Value[]){v_nm}))) {
  return on_add(on_add(on_str("  "), f_gen_callexpr((const Value[]){v_nm, v_ar, v_cx})), on_str(";\n"));
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_cx, "sinks"), v_nm}))) {
  if (on_truthy(on_eq(on_len(v_ar), on_int(0)))) {
  return on_add(on_add(on_str("  on_effect("), f_cstr((const Value[]){v_nm})), on_str(", 0, 0);\n"));
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("  { Value _args[] = { "), f_gen_arglist((const Value[]){v_ar, on_int(0), v_cx})), on_str(" };\n    on_effect(")), f_cstr((const Value[]){v_nm})), on_str(", ")), f_int_str((const Value[]){on_len(v_ar)})), on_str(", _args); }\n"));
  }
  } else {
  if (on_truthy(f_is_variant((const Value[]){v_nm}))) {
  return on_str("  /* enum ctor stmt */\n");
  } else {
  return on_add(on_add(on_str("  "), f_gen_callexpr((const Value[]){v_nm, v_ar, v_cx})), on_str(";\n"));
  }
  }
  }
  return on_unit();
}
Value f_gen_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_cx = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  return f_gen_stmts((const Value[]){v_ss, on_add(v_i, on_int(1)), on_add(v_acc, f_gen_stmt((const Value[]){on_index(v_ss, v_i), v_cx})), v_cx});
  }
  return on_unit();
}
Value f_gen_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cx = argv[1];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("  Value v_"), v_nm), on_str(" = ")), f_gen_expr((const Value[]){v_e, v_cx})), on_str(";\n"));
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("  v_"), v_nm), on_str(" = ")), f_gen_expr((const Value[]){v_e, v_cx})), on_str(";\n"));
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_gen_call_stmt((const Value[]){v_nm, v_ar, v_cx});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return on_add(on_add(on_str("  return "), f_gen_expr((const Value[]){v_e, v_cx})), on_str(";\n"));
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("  if (on_truthy("), f_gen_expr((const Value[]){v_c, v_cx})), on_str(")) {\n")), f_gen_stmts((const Value[]){v_tb, on_int(0), on_str(""), v_cx})), on_str("  } else {\n")), f_gen_stmts((const Value[]){v_eb, on_int(0), on_str(""), v_cx})), on_str("  }\n"));
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_add(on_add(on_add(on_add(on_str("  while (on_truthy("), f_gen_expr((const Value[]){v_c, v_cx})), on_str(")) {\n")), f_gen_stmts((const Value[]){v_wb, on_int(0), on_str(""), v_cx})), on_str("  }\n"));
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_gen_match((const Value[]){v_scrut, v_arms, v_cx});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_gen_stmts((const Value[]){v_bd, on_int(0), on_str(""), v_cx});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_gen_stmts((const Value[]){v_bd, on_int(0), on_str(""), v_cx});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_gen_stmts((const Value[]){v_bd, on_int(0), on_str(""), v_cx});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_gen_stmts((const Value[]){v_bd, on_int(0), on_str(""), v_cx});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_gen_binds(const Value *argv) {
  (void)argv;
  Value v_binds = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_binds)))) {
  return on_str("");
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_str("    Value v_"), on_index(v_binds, v_i)), on_str(" = on_payload(_m, ")), f_int_str((const Value[]){v_i})), on_str(");\n")), f_gen_binds((const Value[]){v_binds, on_add(v_i, on_int(1))}));
  }
  return on_unit();
}
Value f_gen_arm(const Value *argv) {
  (void)argv;
  Value v_arm = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  if (on_truthy(on_eq(on_field(v_arm, "pname"), on_str("_")))) {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(on_add(on_str("  if (1) {\n"), f_gen_stmts((const Value[]){on_field(v_arm, "body"), on_int(0), on_str(""), v_cx})), on_str("  }\n"));
  } else {
  return on_add(on_add(on_str("  else {\n"), f_gen_stmts((const Value[]){on_field(v_arm, "body"), on_int(0), on_str(""), v_cx})), on_str("  }\n"));
  }
  } else {
  if (on_truthy(on_eq(v_i, on_int(0)))) {
  return on_add(on_add(on_add(on_add(on_add(on_str("  if (strcmp(on_enum_tag(_m), "), f_cstr((const Value[]){on_field(v_arm, "pname")})), on_str(") == 0) {\n")), f_gen_binds((const Value[]){on_field(v_arm, "binds"), on_int(0)})), f_gen_stmts((const Value[]){on_field(v_arm, "body"), on_int(0), on_str(""), v_cx})), on_str("  }\n"));
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_str("  else if (strcmp(on_enum_tag(_m), "), f_cstr((const Value[]){on_field(v_arm, "pname")})), on_str(") == 0) {\n")), f_gen_binds((const Value[]){on_field(v_arm, "binds"), on_int(0)})), f_gen_stmts((const Value[]){on_field(v_arm, "body"), on_int(0), on_str(""), v_cx})), on_str("  }\n"));
  }
  }
  return on_unit();
}
Value f_gen_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_str("");
  } else {
  return on_add(f_gen_arm((const Value[]){on_index(v_arms, v_i), v_i, v_cx}), f_gen_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), v_cx}));
  }
  return on_unit();
}
Value f_gen_match(const Value *argv) {
  (void)argv;
  Value v_scrut = argv[0];
  Value v_arms = argv[1];
  Value v_cx = argv[2];
  return on_add(on_add(on_add(on_add(on_str("  { Value _m = "), f_gen_expr((const Value[]){v_scrut, v_cx})), on_str(";\n")), f_gen_arms((const Value[]){v_arms, on_int(0), v_cx})), on_str("  }\n"));
  return on_unit();
}
Value f_collect_fns(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return f_collect_fns((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, v_fname)});
  }
  else {
  return f_collect_fns((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_unpack_params(const Value *argv) {
  (void)argv;
  Value v_ps = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_ps)))) {
  return on_str("");
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_str("  Value v_"), on_index(v_ps, v_i)), on_str(" = argv[")), f_int_str((const Value[]){v_i})), on_str("];\n")), f_unpack_params((const Value[]){v_ps, on_add(v_i, on_int(1))}));
  }
  return on_unit();
}
Value f_gen_protos(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return f_gen_protos((const Value[]){v_ss, on_add(v_i, on_int(1)), on_add(on_add(on_add(v_acc, on_str("Value f_")), v_fname), on_str("(const Value *argv);\n"))});
  }
  else {
  return f_gen_protos((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_gen_fndefs(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_cx = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return f_gen_fndefs((const Value[]){v_ss, on_add(v_i, on_int(1)), on_add(on_add(on_add(on_add(on_add(on_add(v_acc, on_str("Value f_")), v_fname), on_str("(const Value *argv) {\n  (void)argv;\n")), f_unpack_params((const Value[]){v_ps, on_int(0)})), f_gen_stmts((const Value[]){v_body, on_int(0), on_str(""), v_cx})), on_str("  return on_unit();\n}\n")), v_cx});
  }
  else {
  return f_gen_fndefs((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_cx});
  }
  }
  }
  return on_unit();
}
Value f_emit_program(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_cx = on_rec((const char*[]){"sinks", "fns", "payload_types"}, (Value[]){f_collect_sinks((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_fns((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_payload_roots((const Value[]){v_ss, on_int(0), on_list(0, 0)})}, 3);
  Value v_dset = f_desc_set((const Value[]){v_ss, on_int(0), on_list(0, 0)});
  Value v_fwds = f_emit_fwds((const Value[]){v_dset, on_int(0)});
  Value v_doms = f_emit_domains((const Value[]){v_ss, on_int(0), on_str("")});
  Value v_descs = f_emit_descs((const Value[]){v_ss, v_dset, on_int(0)});
  Value v_protos = f_gen_protos((const Value[]){v_ss, on_int(0), on_str("")});
  Value v_fns = f_gen_fndefs((const Value[]){v_ss, on_int(0), on_str(""), v_cx});
  Value v_body = f_gen_stmts((const Value[]){v_ss, on_int(0), on_str(""), v_cx});
  return on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_str("#include \"ondos_rt.h\"\n"), v_fwds), v_doms), v_descs), v_protos), v_fns), on_str("static void _on_top(void) {\n")), v_body), on_str("}\n")), on_str("int main(void) {\n  on_trace_start();\n  on_run_big_stack(_on_top);\n  on_trace_end();\n  return 0;\n}\n"));
  return on_unit();
}
Value f_prog_stmts_c(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return v_ss;
  }
  else {
  return on_list((Value[]){v_tree}, 1);
  }
  }
  return on_unit();
}
Value f_collect_imports_c(const Value *argv) {
  (void)argv;
  Value v_stmts = argv[0];
  Value v_i = argv[1];
  Value v_loaded = argv[2];
  Value v_defs = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_stmts)))) {
  return on_enumv("IRc", (Value[]){v_loaded, v_defs}, 2);
  } else {
  { Value _m = on_index(v_stmts, v_i);
  if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_m = on_payload(_m, 0);
  if (on_truthy(f_includes((const Value[]){v_loaded, v_m}))) {
  return f_collect_imports_c((const Value[]){v_stmts, on_add(v_i, on_int(1)), v_loaded, v_defs});
  } else {
  Value v_modstmts = f_prog_stmts_c((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){on_loadSource(v_m)})})});
  { Value _m = f_collect_imports_c((const Value[]){v_modstmts, on_int(0), on_append(v_loaded, v_m), v_defs});
  if (strcmp(on_enum_tag(_m), "IRc") == 0) {
    Value v_loaded2 = on_payload(_m, 0);
    Value v_defs2 = on_payload(_m, 1);
  return f_collect_imports_c((const Value[]){v_stmts, on_add(v_i, on_int(1)), v_loaded2, on_concat(v_defs2, v_modstmts)});
  }
  }
  }
  }
  else {
  return f_collect_imports_c((const Value[]){v_stmts, on_add(v_i, on_int(1)), v_loaded, v_defs});
  }
  }
  }
  return on_unit();
}
Value f_resolve_all_c(const Value *argv) {
  (void)argv;
  Value v_mainsrc = argv[0];
  Value v_mainstmts = f_prog_stmts_c((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){v_mainsrc})})});
  { Value _m = f_collect_imports_c((const Value[]){v_mainstmts, on_int(0), on_list(0, 0), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "IRc") == 0) {
    Value v_loaded = on_payload(_m, 0);
    Value v_defs = on_payload(_m, 1);
  return on_concat(v_defs, v_mainstmts);
  }
  }
  return on_unit();
}
Value f_compile_c(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  return f_emit_program((const Value[]){f_resolve_all_c((const Value[]){v_src})});
  return on_unit();
}
static void _on_top(void) {
  Value v_src = on_loadSource(on_str("input.wave"));
  Value v_c = f_compile_c((const Value[]){v_src});
  { Value _args[] = { v_c };
    on_effect("emit", 1, _args); }
}
int main(void) {
  on_trace_start();
  on_run_big_stack(_on_top);
  on_trace_end();
  return 0;
}
