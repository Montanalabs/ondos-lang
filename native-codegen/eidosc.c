#include "eidos_rt.h"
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
  return f__map_loop((const Value[]){v_f, v_xs, ei_int(0), ei_list(0, 0)});
  return ei_unit();
}
Value f__map_loop(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  return f__map_loop((const Value[]){v_f, v_xs, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_call(v_f, (const Value[]){ei_index(v_xs, v_i)}, 1))});
  }
  return ei_unit();
}
Value f_filter(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  return f__filter_loop((const Value[]){v_pred, v_xs, ei_int(0), ei_list(0, 0)});
  return ei_unit();
}
Value f__filter_loop(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_call(v_pred, (const Value[]){ei_index(v_xs, v_i)}, 1))) {
  return f__filter_loop((const Value[]){v_pred, v_xs, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, v_i))});
  } else {
  return f__filter_loop((const Value[]){v_pred, v_xs, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_reduce(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_init = argv[1];
  Value v_xs = argv[2];
  return f__reduce_loop((const Value[]){v_f, v_init, v_xs, ei_int(0)});
  return ei_unit();
}
Value f__reduce_loop(const Value *argv) {
  (void)argv;
  Value v_f = argv[0];
  Value v_acc = argv[1];
  Value v_xs = argv[2];
  Value v_i = argv[3];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  return f__reduce_loop((const Value[]){v_f, ei_call(v_f, (const Value[]){v_acc, ei_index(v_xs, v_i)}, 2), v_xs, ei_add(v_i, ei_int(1))});
  }
  return ei_unit();
}
Value f__add(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  return ei_add(v_a, v_b);
  return ei_unit();
}
Value f_sum(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return f_reduce((const Value[]){ei_fn("_add", (void*)f__add), ei_int(0), v_xs});
  return ei_unit();
}
Value f_reverse(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return f__reverse_loop((const Value[]){v_xs, ei_len(v_xs), ei_list(0, 0)});
  return ei_unit();
}
Value f__reverse_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return v_acc;
  } else {
  return f__reverse_loop((const Value[]){v_xs, ei_sub(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, ei_sub(v_i, ei_int(1))))});
  }
  return ei_unit();
}
Value f_range(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  return f__range_loop((const Value[]){ei_int(0), v_n, ei_list(0, 0)});
  return ei_unit();
}
Value f__range_loop(const Value *argv) {
  (void)argv;
  Value v_i = argv[0];
  Value v_n = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(v_i, v_n))) {
  return v_acc;
  } else {
  return f__range_loop((const Value[]){ei_add(v_i, ei_int(1)), v_n, ei_append(v_acc, v_i)});
  }
  return ei_unit();
}
Value f_includes(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  return f__includes_loop((const Value[]){v_xs, v_x, ei_int(0)});
  return ei_unit();
}
Value f__includes_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(ei_eq(ei_index(v_xs, v_i), v_x))) {
  return ei_bool(1);
  } else {
  return f__includes_loop((const Value[]){v_xs, v_x, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_find_index(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  return f__find_loop((const Value[]){v_xs, v_x, ei_int(0)});
  return ei_unit();
}
Value f__find_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_x = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return ei_sub(ei_int(0), ei_int(1));
  } else {
  if (ei_truthy(ei_eq(ei_index(v_xs, v_i), v_x))) {
  return v_i;
  } else {
  return f__find_loop((const Value[]){v_xs, v_x, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_take(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  return f__take_loop((const Value[]){v_xs, v_n, ei_int(0), ei_list(0, 0)});
  return ei_unit();
}
Value f__take_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_eq(v_i, v_n))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  return f__take_loop((const Value[]){v_xs, v_n, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, v_i))});
  }
  }
  return ei_unit();
}
Value f_drop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  return f__drop_loop((const Value[]){v_xs, v_n, ei_int(0), ei_list(0, 0)});
  return ei_unit();
}
Value f__drop_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_n = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_ge(v_i, v_n))) {
  return f__drop_loop((const Value[]){v_xs, v_n, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, v_i))});
  } else {
  return f__drop_loop((const Value[]){v_xs, v_n, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_any(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  return f__any_loop((const Value[]){v_pred, v_xs, ei_int(0)});
  return ei_unit();
}
Value f__any_loop(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(ei_call(v_pred, (const Value[]){ei_index(v_xs, v_i)}, 1))) {
  return ei_bool(1);
  } else {
  return f__any_loop((const Value[]){v_pred, v_xs, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_all(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  return f__all_loop((const Value[]){v_pred, v_xs, ei_int(0)});
  return ei_unit();
}
Value f__all_loop(const Value *argv) {
  (void)argv;
  Value v_pred = argv[0];
  Value v_xs = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(ei_call(v_pred, (const Value[]){ei_index(v_xs, v_i)}, 1))) {
  return f__all_loop((const Value[]){v_pred, v_xs, ei_add(v_i, ei_int(1))});
  } else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_concat(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_ys = argv[1];
  return f__concat_loop((const Value[]){v_xs, v_ys, ei_int(0)});
  return ei_unit();
}
Value f__concat_loop(const Value *argv) {
  (void)argv;
  Value v_acc = argv[0];
  Value v_ys = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_len(v_ys)))) {
  return v_acc;
  } else {
  return f__concat_loop((const Value[]){ei_append(v_acc, ei_index(v_ys, v_i)), v_ys, ei_add(v_i, ei_int(1))});
  }
  return ei_unit();
}
Value f_first(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return ei_index(v_xs, ei_int(0));
  return ei_unit();
}
Value f_last(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return ei_index(v_xs, ei_sub(ei_len(v_xs), ei_int(1)));
  return ei_unit();
}
Value f__mul(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  return ei_mul(v_a, v_b);
  return ei_unit();
}
Value f_product(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  return f_reduce((const Value[]){ei_fn("_mul", (void*)f__mul), ei_int(1), v_xs});
  return ei_unit();
}
Value f_is_empty(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return ei_eq(ei_len(v_s), ei_int(0));
  return ei_unit();
}
Value f_join(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_sep = argv[1];
  if (ei_truthy(ei_eq(ei_len(v_xs), ei_int(0)))) {
  return ei_str("");
  } else {
  return f__join_loop((const Value[]){v_xs, v_sep, ei_int(1), ei_index(v_xs, ei_int(0))});
  }
  return ei_unit();
}
Value f__join_loop(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_sep = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_eq(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  return f__join_loop((const Value[]){v_xs, v_sep, ei_add(v_i, ei_int(1)), ei_add(ei_add(v_acc, v_sep), ei_index(v_xs, v_i))});
  }
  return ei_unit();
}
Value f_repeat(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_n = argv[1];
  return f__repeat_loop((const Value[]){v_s, v_n, ei_str("")});
  return ei_unit();
}
Value f__repeat_loop(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_n = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(v_n, ei_int(0)))) {
  return v_acc;
  } else {
  return f__repeat_loop((const Value[]){v_s, ei_sub(v_n, ei_int(1)), ei_add(v_acc, v_s)});
  }
  return ei_unit();
}
Value f_char_at(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  return ei_substring(v_s, v_i, ei_add(v_i, ei_int(1)));
  return ei_unit();
}
Value f_is_digit(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_bool(ei_truthy(ei_ge(v_c, ei_str("0"))) && ei_truthy(ei_le(v_c, ei_str("9"))));
  return ei_unit();
}
Value f_is_alpha(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_ge(v_c, ei_str("a"))) && ei_truthy(ei_le(v_c, ei_str("z"))))) || ei_truthy(ei_bool(ei_truthy(ei_ge(v_c, ei_str("A"))) && ei_truthy(ei_le(v_c, ei_str("Z"))))))) || ei_truthy(ei_eq(v_c, ei_str("_"))));
  return ei_unit();
}
Value f_is_alnum(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_bool(ei_truthy(f_is_alpha((const Value[]){v_c})) || ei_truthy(f_is_digit((const Value[]){v_c})));
  return ei_unit();
}
Value f_is_space(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_c, ei_str(" "))) || ei_truthy(ei_eq(v_c, ei_str("\n"))))) || ei_truthy(ei_eq(v_c, ei_str("	"))));
  return ei_unit();
}
Value f_is_not_newline(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_ne(v_c, ei_str("\n"));
  return ei_unit();
}
Value f_scan_while(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_pred = argv[2];
  if (ei_truthy(ei_eq(v_i, ei_len(v_s)))) {
  return v_i;
  } else {
  if (ei_truthy(ei_call(v_pred, (const Value[]){f_char_at((const Value[]){v_s, v_i})}, 1))) {
  return f_scan_while((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_pred});
  } else {
  return v_i;
  }
  }
  return ei_unit();
}
Value f_lex_count_nl(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_e = argv[2];
  Value v_n = argv[3];
  if (ei_truthy(ei_ge(v_i, v_e))) {
  return v_n;
  } else {
  if (ei_truthy(ei_eq(f_char_at((const Value[]){v_s, v_i}), ei_str("\n")))) {
  return f_lex_count_nl((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_e, ei_add(v_n, ei_int(1))});
  } else {
  return f_lex_count_nl((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_e, v_n});
  }
  }
  return ei_unit();
}
Value f_lex(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return f_lex_loop((const Value[]){v_s, ei_int(0), ei_list(0, 0), ei_int(1)});
  return ei_unit();
}
Value f_lex_loop(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_toks = argv[2];
  Value v_ln = argv[3];
  if (ei_truthy(ei_eq(v_i, ei_len(v_s)))) {
  return v_toks;
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (ei_truthy(ei_eq(v_c, ei_str("\n")))) {
  return f_lex_loop((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_toks, ei_add(v_ln, ei_int(1))});
  } else {
  if (ei_truthy(f_is_space((const Value[]){v_c}))) {
  return f_lex_loop((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_toks, v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("#")))) {
  return f_lex_loop((const Value[]){v_s, f_scan_while((const Value[]){v_s, v_i, ei_fn("is_not_newline", (void*)f_is_not_newline)}), v_toks, v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\"")))) {
  { Value _m = f_scan_string((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_str("")});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_str = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_lex_loop((const Value[]){v_s, v_e, ei_append(v_toks, ei_rec((const char*[]){"kind", "value", "line"}, (Value[]){ei_str("STR"), v_str, v_ln}, 3)), f_lex_count_nl((const Value[]){v_s, v_i, v_e, v_ln})});
  }
  }
  } else {
  if (ei_truthy(f_is_alpha((const Value[]){v_c}))) {
  Value v_e = f_scan_while((const Value[]){v_s, v_i, ei_fn("is_alnum", (void*)f_is_alnum)});
  return f_lex_loop((const Value[]){v_s, v_e, ei_append(v_toks, ei_rec((const char*[]){"kind", "value", "line"}, (Value[]){ei_str("IDENT"), ei_substring(v_s, v_i, v_e), v_ln}, 3)), v_ln});
  } else {
  if (ei_truthy(f_is_digit((const Value[]){v_c}))) {
  Value v_e = f_scan_while((const Value[]){v_s, v_i, ei_fn("is_digit", (void*)f_is_digit)});
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_lt(ei_add(v_e, ei_int(1)), ei_len(v_s))) && ei_truthy(ei_eq(f_char_at((const Value[]){v_s, v_e}), ei_str("."))))) && ei_truthy(f_is_digit((const Value[]){f_char_at((const Value[]){v_s, ei_add(v_e, ei_int(1))})}))))) {
  Value v_e2 = f_scan_while((const Value[]){v_s, ei_add(v_e, ei_int(1)), ei_fn("is_digit", (void*)f_is_digit)});
  return f_lex_loop((const Value[]){v_s, v_e2, ei_append(v_toks, ei_rec((const char*[]){"kind", "value", "line"}, (Value[]){ei_str("DEC"), ei_substring(v_s, v_i, v_e2), v_ln}, 3)), v_ln});
  } else {
  return f_lex_loop((const Value[]){v_s, v_e, ei_append(v_toks, ei_rec((const char*[]){"kind", "value", "line"}, (Value[]){ei_str("INT"), ei_substring(v_s, v_i, v_e), v_ln}, 3)), v_ln});
  }
  } else {
  Value v_c2 = f_char_at((const Value[]){v_s, ei_add(v_i, ei_int(1))});
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_c, ei_str("="))) || ei_truthy(ei_eq(v_c, ei_str("<"))))) || ei_truthy(ei_eq(v_c, ei_str(">"))))) || ei_truthy(ei_eq(v_c, ei_str("!"))))) && ei_truthy(ei_eq(v_c2, ei_str("="))))) || ei_truthy(ei_bool(ei_truthy(ei_eq(v_c, ei_str("="))) && ei_truthy(ei_eq(v_c2, ei_str(">")))))))) {
  return f_lex_loop((const Value[]){v_s, ei_add(v_i, ei_int(2)), ei_append(v_toks, ei_rec((const char*[]){"kind", "value", "line"}, (Value[]){ei_str("PUNCT"), ei_add(v_c, v_c2), v_ln}, 3)), v_ln});
  } else {
  return f_lex_loop((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_append(v_toks, ei_rec((const char*[]){"kind", "value", "line"}, (Value[]){ei_str("PUNCT"), v_c, v_ln}, 3)), v_ln});
  }
  }
  }
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_scan_string(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_s)))) {
  return ei_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (ei_truthy(ei_eq(v_c, ei_str("\"")))) {
  return ei_enumv("PR", (Value[]){v_acc, ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\\")))) {
  return f_scan_string((const Value[]){v_s, ei_add(v_i, ei_int(2)), ei_add(v_acc, f_unescape((const Value[]){f_char_at((const Value[]){v_s, ei_add(v_i, ei_int(1))})}))});
  } else {
  return f_scan_string((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(v_acc, v_c)});
  }
  }
  }
  return ei_unit();
}
Value f_unescape(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  if (ei_truthy(ei_eq(v_e, ei_str("n")))) {
  return ei_str("\n");
  } else {
  if (ei_truthy(ei_eq(v_e, ei_str("t")))) {
  return ei_str("	");
  } else {
  if (ei_truthy(ei_eq(v_e, ei_str("\\")))) {
  return ei_str("\\");
  } else {
  if (ei_truthy(ei_eq(v_e, ei_str("\"")))) {
  return ei_str("\"");
  } else {
  return v_e;
  }
  }
  }
  }
  return ei_unit();
}
Value f_tok_kind(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_toks)))) {
  return ei_str("EOF");
  } else {
  return ei_field(ei_index(v_toks, v_i), "kind");
  }
  return ei_unit();
}
Value f_tok_val(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_toks)))) {
  return ei_str("");
  } else {
  return ei_field(ei_index(v_toks, v_i), "value");
  }
  return ei_unit();
}
Value f_tok_line(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_toks)))) {
  return ei_int(0);
  } else {
  return ei_field(ei_index(v_toks, v_i), "line");
  }
  return ei_unit();
}
Value f_parse_program(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_int(0), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_ss = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  return ei_enumv("Prog", (Value[]){v_ss}, 1);
  }
  }
  return ei_unit();
}
Value f_parse_seq(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_toks)))) {
  return ei_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("}")))) {
  return ei_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  { Value _m = f_parse_stmt((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_nd = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  if (ei_truthy(ei_le(v_ps, v_i))) {
  return f_parse_seq((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_nd)});
  } else {
  return f_parse_seq((const Value[]){v_toks, v_ps, ei_append(v_acc, v_nd)});
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_stmt(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_k = f_tok_val((const Value[]){v_toks, v_i});
  if (ei_truthy(ei_eq(v_k, ei_str("let")))) {
  return f_parse_let((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("import")))) {
  return f_parse_import((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("grant")))) {
  return f_parse_grant((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("budget")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("Budget", (Value[]){f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))})}, 1), ei_add(v_i, ei_int(2))}, 2);
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("allow")))) {
  return f_parse_allow((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0)});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("fn")))) {
  return f_parse_fn((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("return")))) {
  return f_parse_return((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("if")))) {
  return f_parse_if((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("while")))) {
  return f_parse_while((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("type")))) {
  return f_parse_type((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("match")))) {
  return f_parse_match((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("quarantined")))) {
  return f_parse_block((const Value[]){v_toks, v_i, ei_str("quar")});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("privileged")))) {
  return f_parse_block((const Value[]){v_toks, v_i, ei_str("priv")});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("commit")))) {
  return f_parse_block((const Value[]){v_toks, v_i, ei_str("commit")});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("using")))) {
  return f_parse_using((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0)});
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
  return ei_unit();
}
Value f_parse_let(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_name = f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(3))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Let", (Value[]){v_name, v_e}, 2), v_ps}, 2);
  }
  }
  return ei_unit();
}
Value f_parse_import(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_import_tail((const Value[]){v_toks, ei_add(v_i, ei_int(1)), f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))})});
  return ei_unit();
}
Value f_parse_import_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str("/")))) {
  return f_parse_import_tail((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_add(ei_add(v_acc, ei_str("/")), f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(2))}))});
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("Import", (Value[]){v_acc}, 1), ei_add(v_i, ei_int(1))}, 2);
  }
  return ei_unit();
}
Value f_parse_block(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_kind = argv[2];
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_ss = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(v_kind, ei_str("quar")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("Quar", (Value[]){v_ss}, 1), ei_add(v_ps, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(v_kind, ei_str("commit")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("Commit", (Value[]){v_ss}, 1), ei_add(v_ps, ei_int(1))}, 2);
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("Priv", (Value[]){v_ss}, 1), ei_add(v_ps, ei_int(1))}, 2);
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_fn(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_name = f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  { Value _m = f_parse_params((const Value[]){v_toks, ei_add(v_i, ei_int(3)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_ps = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_p, ei_int(1)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_body = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("FnDef", (Value[]){v_name, v_ps, v_body, f_tok_line((const Value[]){v_toks, v_i})}, 4), ei_add(v_p2, ei_int(1))}, 2);
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_params(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(")")))) {
  return ei_enumv("PR", (Value[]){v_acc, ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_parse_params((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  return f_parse_params((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return ei_unit();
}
Value f_parse_return(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Ret", (Value[]){v_e}, 1), v_p}, 2);
  }
  }
  return ei_unit();
}
Value f_parse_if(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_p, ei_int(1)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_tb = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_p2, ei_int(1))}), ei_str("else")))) {
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_p2, ei_int(3)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_eb = ei_payload(_m, 0);
    Value v_p3 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("If", (Value[]){v_c, v_tb, v_eb}, 3), ei_add(v_p3, ei_int(1))}, 2);
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("If", (Value[]){v_c, v_tb, ei_list(0, 0)}, 3), ei_add(v_p2, ei_int(1))}, 2);
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_while(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_p, ei_int(1)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_wb = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("While", (Value[]){v_c, v_wb}, 2), ei_add(v_p2, ei_int(1))}, 2);
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_type(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_variants((const Value[]){v_toks, f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_add(v_i, ei_int(3)), ei_list(0, 0), ei_list(0, 0), f_tok_line((const Value[]){v_toks, v_i})});
  return ei_unit();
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
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str("(")))) {
  { Value _m = f_count_ptypes((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_pl = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_p}), ei_str("|")))) {
  return f_parse_variants((const Value[]){v_toks, v_tname, ei_add(v_p, ei_int(1)), ei_append(v_vnames, v_vname), ei_append(v_ptypess, v_pl), v_ln});
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("TypeDecl", (Value[]){v_tname, ei_append(v_vnames, v_vname), ei_append(v_ptypess, v_pl), v_ln}, 4), v_p}, 2);
  }
  }
  }
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str("|")))) {
  return f_parse_variants((const Value[]){v_toks, v_tname, ei_add(v_i, ei_int(2)), ei_append(v_vnames, v_vname), ei_append(v_ptypess, ei_list(0, 0)), v_ln});
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("TypeDecl", (Value[]){v_tname, ei_append(v_vnames, v_vname), ei_append(v_ptypess, ei_list(0, 0)), v_ln}, 4), ei_add(v_i, ei_int(1))}, 2);
  }
  }
  return ei_unit();
}
Value f_count_ptypes(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(")")))) {
  return ei_enumv("PR", (Value[]){v_acc, ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_count_ptypes((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  return f_count_ptypes((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return ei_unit();
}
Value f_parse_match(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  { Value _m = f_parse_arms((const Value[]){v_toks, ei_add(v_p, ei_int(1)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_arms = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Match", (Value[]){v_scrut, v_arms, f_tok_line((const Value[]){v_toks, v_i})}, 3), ei_add(v_p2, ei_int(1))}, 2);
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_arms(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("}")))) {
  return ei_enumv("PR", (Value[]){v_acc, v_i}, 2);
  } else {
  { Value _m = f_parse_arm((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_arm = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_arms((const Value[]){v_toks, v_p, ei_append(v_acc, v_arm)});
  }
  }
  }
  return ei_unit();
}
Value f_parse_arm(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_pname = f_tok_val((const Value[]){v_toks, v_i});
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str("(")))) {
  { Value _m = f_parse_binds((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_binds = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_p, ei_int(2)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_body = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_rec((const char*[]){"pname", "binds", "body"}, (Value[]){v_pname, v_binds, v_body}, 3), ei_add(v_p2, ei_int(1))}, 2);
  }
  }
  }
  }
  } else {
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_i, ei_int(3)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_body = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_rec((const char*[]){"pname", "binds", "body"}, (Value[]){v_pname, ei_list(0, 0), v_body}, 3), ei_add(v_p2, ei_int(1))}, 2);
  }
  }
  }
  return ei_unit();
}
Value f_parse_binds(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(")")))) {
  return ei_enumv("PR", (Value[]){v_acc, ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_parse_binds((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  return f_parse_binds((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return ei_unit();
}
Value f_parse_using(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_caps = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("{")))) {
  { Value _m = f_parse_seq((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_bd = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Using", (Value[]){v_caps, v_bd}, 2), ei_add(v_p, ei_int(1))}, 2);
  }
  }
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_parse_using((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_caps});
  } else {
  return f_parse_using((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_append(v_caps, f_tok_val((const Value[]){v_toks, v_i}))});
  }
  }
  return ei_unit();
}
Value f_parse_allow(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_acc2 = ei_append(v_acc, f_tok_val((const Value[]){v_toks, v_i}));
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str(",")))) {
  return f_parse_allow((const Value[]){v_toks, ei_add(v_i, ei_int(2)), v_acc2});
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("Allow", (Value[]){v_acc2}, 1), ei_add(v_i, ei_int(1))}, 2);
  }
  return ei_unit();
}
Value f_parse_grant(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_grant_entries((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0), ei_list(0, 0), f_tok_line((const Value[]){v_toks, v_i})});
  return ei_unit();
}
Value f_parse_grant_entries(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_mods = argv[3];
  Value v_ln = argv[4];
  Value v_nm = f_tok_val((const Value[]){v_toks, v_i});
  { Value _m = f_scan_mods((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_ms = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  Value v_names2 = ei_append(v_names, v_nm);
  Value v_mods2 = ei_append(v_mods, v_ms);
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_p}), ei_str(",")))) {
  return f_parse_grant_entries((const Value[]){v_toks, ei_add(v_p, ei_int(1)), v_names2, v_mods2, v_ln});
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("Grant", (Value[]){v_names2, v_mods2, v_ln}, 3), v_p}, 2);
  }
  }
  }
  return ei_unit();
}
Value f_scan_mods(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_v = f_tok_val((const Value[]){v_toks, v_i});
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_v, ei_str("input"))) || ei_truthy(ei_eq(v_v, ei_str("trusted"))))) || ei_truthy(ei_eq(v_v, ei_str("irreversible"))))) || ei_truthy(ei_eq(v_v, ei_str("reversible")))))) {
  return f_scan_mods((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_v)});
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_v, ei_str("cost"))) || ei_truthy(ei_eq(v_v, ei_str("confidence")))))) {
  return f_scan_mods((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_append(ei_append(v_acc, v_v), f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}))});
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str(":")))) {
  return f_scan_mods((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_append(ei_append(v_acc, ei_str(":kind")), f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}))});
  } else {
  return ei_enumv("PR", (Value[]){v_acc, v_i}, 2);
  }
  }
  }
  return ei_unit();
}
Value f_parse_stmt_expr(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_p}), ei_str("=")))) {
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_p, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_rhs = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Asgn", (Value[]){f_var_name((const Value[]){v_e}), v_rhs}, 2), v_p2}, 2);
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_e, v_p}, 2);
  }
  }
  }
  return ei_unit();
}
Value f_var_name(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return v_nm;
  }
  else if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_b = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_b = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_b = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_b = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_s = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fn2 = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_b = ei_payload(_m, 2);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_x = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_str("");
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_parse_expr(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_or((const Value[]){v_toks, v_i});
  return ei_unit();
}
Value f_parse_or(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_and((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_l = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_or_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return ei_unit();
}
Value f_parse_or_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("or")))) {
  { Value _m = f_parse_and((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_r = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_or_tail((const Value[]){v_toks, v_p, ei_enumv("Bin", (Value[]){ei_str("or"), v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return ei_unit();
}
Value f_parse_and(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_cmp((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_l = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_and_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return ei_unit();
}
Value f_parse_and_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("and")))) {
  { Value _m = f_parse_cmp((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_r = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_and_tail((const Value[]){v_toks, v_p, ei_enumv("Bin", (Value[]){ei_str("and"), v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return ei_unit();
}
Value f_is_cmp(const Value *argv) {
  (void)argv;
  Value v_op = argv[0];
  return ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("=="))) || ei_truthy(ei_eq(v_op, ei_str("!="))))) || ei_truthy(ei_eq(v_op, ei_str("<"))))) || ei_truthy(ei_eq(v_op, ei_str(">"))))) || ei_truthy(ei_eq(v_op, ei_str("<="))))) || ei_truthy(ei_eq(v_op, ei_str(">="))));
  return ei_unit();
}
Value f_parse_cmp(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_add((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_l = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  if (ei_truthy(f_is_cmp((const Value[]){f_tok_val((const Value[]){v_toks, v_p})}))) {
  { Value _m = f_parse_add((const Value[]){v_toks, ei_add(v_p, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_r = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Bin", (Value[]){f_tok_val((const Value[]){v_toks, v_p}), v_l, v_r, f_tok_line((const Value[]){v_toks, v_p})}, 4), v_p2}, 2);
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_l, v_p}, 2);
  }
  }
  }
  return ei_unit();
}
Value f_parse_add(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_mul((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_l = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_add_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return ei_unit();
}
Value f_parse_add_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  Value v_op = f_tok_val((const Value[]){v_toks, v_i});
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("+"))) || ei_truthy(ei_eq(v_op, ei_str("-")))))) {
  { Value _m = f_parse_mul((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_r = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_add_tail((const Value[]){v_toks, v_p, ei_enumv("Bin", (Value[]){v_op, v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return ei_unit();
}
Value f_parse_mul(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_postfix((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_l = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_mul_tail((const Value[]){v_toks, v_p, v_l});
  }
  }
  return ei_unit();
}
Value f_parse_postfix(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_atom((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_node = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_postfix_tail((const Value[]){v_toks, v_p, v_node});
  }
  }
  return ei_unit();
}
Value f_parse_postfix_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_node = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(".")))) {
  return f_parse_postfix_tail((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_enumv("FieldAcc", (Value[]){v_node, f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), f_tok_line((const Value[]){v_toks, v_i})}, 3)});
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("[")))) {
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_idx = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_postfix_tail((const Value[]){v_toks, ei_add(v_p, ei_int(1)), ei_enumv("IndexAcc", (Value[]){v_node, v_idx, f_tok_line((const Value[]){v_toks, v_i})}, 3)});
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_node, v_i}, 2);
  }
  }
  return ei_unit();
}
Value f_parse_mul_tail(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_l = argv[2];
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("*"))) || ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("/")))))) {
  Value v_op = f_tok_val((const Value[]){v_toks, v_i});
  { Value _m = f_parse_postfix((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_r = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_mul_tail((const Value[]){v_toks, v_p, ei_enumv("Bin", (Value[]){v_op, v_l, v_r, f_tok_line((const Value[]){v_toks, v_i})}, 4)});
  }
  }
  } else {
  return ei_enumv("PR", (Value[]){v_l, v_i}, 2);
  }
  return ei_unit();
}
Value f_parse_atom(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_k = f_tok_kind((const Value[]){v_toks, v_i});
  Value v_v = f_tok_val((const Value[]){v_toks, v_i});
  if (ei_truthy(ei_eq(v_k, ei_str("STR")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("StrLit", (Value[]){v_v}, 1), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("INT")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("IntLit", (Value[]){v_v}, 1), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_v, ei_str("true"))) || ei_truthy(ei_eq(v_v, ei_str("false")))))) {
  return ei_enumv("PR", (Value[]){ei_enumv("BoolLit", (Value[]){v_v}, 1), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str("-")))) {
  { Value _m = f_parse_atom((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Bin", (Value[]){ei_str("-"), ei_enumv("IntLit", (Value[]){ei_str("0")}, 1), v_e, f_tok_line((const Value[]){v_toks, v_i})}, 4), v_p}, 2);
  }
  }
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_v, ei_str("map"))) && ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str("{")))))) {
  return f_parse_map((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str("[")))) {
  return f_parse_list((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str("{")))) {
  return f_parse_record((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str("(")))) {
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){v_e, ei_add(v_p, ei_int(1))}, 2);
  }
  }
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str("fetch")))) {
  return f_parse_fetch((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_v, ei_str("extract")))) {
  return f_parse_extract((const Value[]){v_toks, v_i});
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("DEC")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("DecLit", (Value[]){v_v}, 1), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(v_k, ei_str("STR")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("StrLit", (Value[]){v_v}, 1), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str("(")))) {
  return f_parse_call((const Value[]){v_toks, v_i});
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("VarRef", (Value[]){v_v}, 1), ei_add(v_i, ei_int(1))}, 2);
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
  return ei_unit();
}
Value f_parse_list(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_list_elems((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0)});
  return ei_unit();
}
Value f_parse_list_elems(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("]")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("ListLit", (Value[]){v_acc}, 1), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_parse_list_elems((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_list_elems((const Value[]){v_toks, v_p, ei_append(v_acc, v_e)});
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_map(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_map_entries((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_list(0, 0), ei_list(0, 0)});
  return ei_unit();
}
Value f_parse_map_entries(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_ks = argv[2];
  Value v_vs = argv[3];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("}")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("MapLit", (Value[]){v_ks, v_vs}, 2), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_parse_map_entries((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_ks, v_vs});
  } else {
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_kk = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_p, ei_int(1))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_vv = ei_payload(_m, 0);
    Value v_p2 = ei_payload(_m, 1);
  return f_parse_map_entries((const Value[]){v_toks, v_p2, ei_append(v_ks, v_kk), ei_append(v_vs, v_vv)});
  }
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_record(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return f_parse_rec_fields((const Value[]){v_toks, ei_add(v_i, ei_int(1)), ei_list(0, 0), ei_list(0, 0)});
  return ei_unit();
}
Value f_parse_rec_fields(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_vals = argv[3];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str("}")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("RecLit", (Value[]){v_names, v_vals}, 2), ei_add(v_i, ei_int(1))}, 2);
  } else {
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(",")))) {
  return f_parse_rec_fields((const Value[]){v_toks, ei_add(v_i, ei_int(1)), v_names, v_vals});
  } else {
  Value v_fname = f_tok_val((const Value[]){v_toks, v_i});
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(2))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_v = ei_payload(_m, 0);
    Value v_p = ei_payload(_m, 1);
  return f_parse_rec_fields((const Value[]){v_toks, v_p, ei_append(v_names, v_fname), ei_append(v_vals, v_v)});
  }
  }
  }
  }
  return ei_unit();
}
Value f_parse_fetch(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  return ei_enumv("PR", (Value[]){ei_enumv("Fetch", (Value[]){f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(2))})}, 1), ei_add(v_i, ei_int(4))}, 2);
  return ei_unit();
}
Value f_parse_extract(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_ty = f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(2))});
  { Value _m = f_parse_expr((const Value[]){v_toks, ei_add(v_i, ei_int(5))});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_ps, ei_int(1))}), ei_str("confidence")))) {
  return ei_enumv("PR", (Value[]){ei_enumv("Extract", (Value[]){v_ty, v_e, f_tok_val((const Value[]){v_toks, ei_add(v_ps, ei_int(2))})}, 3), ei_add(v_ps, ei_int(3))}, 2);
  } else {
  return ei_enumv("PR", (Value[]){ei_enumv("Extract", (Value[]){v_ty, v_e, ei_str("100")}, 3), ei_add(v_ps, ei_int(1))}, 2);
  }
  }
  }
  return ei_unit();
}
Value f_parse_call(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  { Value _m = f_parse_args((const Value[]){v_toks, ei_add(v_i, ei_int(2)), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_ar = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  return ei_enumv("PR", (Value[]){ei_enumv("Call", (Value[]){f_tok_val((const Value[]){v_toks, v_i}), v_ar, f_tok_line((const Value[]){v_toks, v_i})}, 3), v_ps}, 2);
  }
  }
  return ei_unit();
}
Value f_parse_args(const Value *argv) {
  (void)argv;
  Value v_toks = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_i}), ei_str(")")))) {
  return ei_enumv("PR", (Value[]){v_acc, ei_add(v_i, ei_int(1))}, 2);
  } else {
  { Value _m = f_parse_expr((const Value[]){v_toks, v_i});
  if (strcmp(ei_enum_tag(_m), "PR") == 0) {
    Value v_e = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, v_ps}), ei_str(",")))) {
  return f_parse_args((const Value[]){v_toks, ei_add(v_ps, ei_int(1)), ei_append(v_acc, v_e)});
  } else {
  return f_parse_args((const Value[]){v_toks, v_ps, ei_append(v_acc, v_e)});
  }
  }
  }
  }
  return ei_unit();
}
Value f_render(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Prog["), f_render_list((const Value[]){v_ss, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Let("), v_nm), ei_str(",")), f_render((const Value[]){v_e})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Quar["), f_render_list((const Value[]){v_bd, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Priv["), f_render_list((const Value[]){v_bd, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Commit["), f_render_list((const Value[]){v_bd, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return ei_add(ei_add(ei_str("Using["), f_render_list((const Value[]){v_bd, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Fetch("), v_src), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Extract("), v_ty), ei_str(",")), f_render((const Value[]){v_e})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Call("), v_nm), ei_str(",")), f_render_list((const Value[]){v_ar, ei_int(0)})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Var("), v_nm), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Int("), v_v), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Dec("), v_v), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("Fn("), v_fname), ei_str(",[")), f_join_strs((const Value[]){v_ps, ei_int(0)})), ei_str("],[")), f_render_list((const Value[]){v_body, ei_int(0)})), ei_str("])"));
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Ret("), f_render((const Value[]){v_e})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("If("), f_render((const Value[]){v_c})), ei_str(",[")), f_render_list((const Value[]){v_tb, ei_int(0)})), ei_str("],[")), f_render_list((const Value[]){v_eb, ei_int(0)})), ei_str("])"));
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("While("), f_render((const Value[]){v_c})), ei_str(",[")), f_render_list((const Value[]){v_wb, ei_int(0)})), ei_str("])"));
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Asgn("), v_nm), ei_str(",")), f_render((const Value[]){v_e})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("Bin("), v_op), ei_str(",")), f_render((const Value[]){v_l})), ei_str(",")), f_render((const Value[]){v_r})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return ei_add(ei_add(ei_str("Rec["), f_join_strs((const Value[]){v_fnames, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Field("), f_render((const Value[]){v_rec})), ei_str(",")), v_fname), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_add(ei_add(ei_str("Map["), f_render_list((const Value[]){v_vexprs, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Index("), f_render((const Value[]){v_cont})), ei_str(",")), f_render((const Value[]){v_idx})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("List["), f_render_list((const Value[]){v_elems, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Type("), v_tname), ei_str(",[")), f_join_strs((const Value[]){v_vnames, ei_int(0)})), ei_str("])"));
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("Match("), f_render((const Value[]){v_scrut})), ei_str(",")), f_int_to_str((const Value[]){ei_len(v_arms)})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Import("), v_mname), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_add(ei_add(ei_str("Grant["), f_join_strs((const Value[]){v_names, ei_int(0)})), ei_str("]"));
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Str("), v_sv), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Bool("), v_bv), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Budget("), v_n), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("Allow["), f_join_strs((const Value[]){v_kinds, ei_int(0)})), ei_str("]"));
  }
  }
  return ei_unit();
}
Value f_int_to_str(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  return ei_add(ei_str(""), v_n);
  return ei_unit();
}
Value f_render_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(f_render((const Value[]){ei_index(v_xs, v_i)}), f_render_list((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  } else {
  return ei_add(ei_add(ei_str(","), f_render((const Value[]){ei_index(v_xs, v_i)})), f_render_list((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  }
  }
  return ei_unit();
}
Value f_join_strs(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(ei_index(v_xs, v_i), f_join_strs((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  } else {
  return ei_add(ei_add(ei_str(","), ei_index(v_xs, v_i)), f_join_strs((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  }
  }
  return ei_unit();
}
Value f_c_escape(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_s)))) {
  return v_acc;
  } else {
  Value v_c = ei_substring(v_s, v_i, ei_add(v_i, ei_int(1)));
  if (ei_truthy(ei_eq(v_c, ei_str("\"")))) {
  return f_c_escape((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(v_acc, ei_str("\\\""))});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\\")))) {
  return f_c_escape((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(v_acc, ei_str("\\\\"))});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\n")))) {
  return f_c_escape((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(v_acc, ei_str("\\n"))});
  } else {
  return f_c_escape((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(v_acc, v_c)});
  }
  }
  }
  }
  return ei_unit();
}
Value f_cstr(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return ei_add(ei_add(ei_str("\""), f_c_escape((const Value[]){v_s, ei_int(0), ei_str("")})), ei_str("\""));
  return ei_unit();
}
Value f_int_str(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  return ei_add(ei_str(""), v_n);
  return ei_unit();
}
Value f_is_variant(const Value *argv) {
  (void)argv;
  Value v_name = argv[0];
  Value v_c = ei_substring(v_name, ei_int(0), ei_int(1));
  return ei_bool(ei_truthy(ei_ge(v_c, ei_str("A"))) && ei_truthy(ei_le(v_c, ei_str("Z"))));
  return ei_unit();
}
Value f_mods_is_sink(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  return ei_bool(ei_truthy(ei_eq(f_includes((const Value[]){v_mods, ei_str("trusted")}), ei_bool(0))) && ei_truthy(ei_eq(f_includes((const Value[]){v_mods, ei_str("input")}), ei_bool(0))));
  return ei_unit();
}
Value f_add_sinks(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_names)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_mods_is_sink((const Value[]){ei_index(v_mods, v_j)}))) {
  return f_add_sinks((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), ei_append(v_acc, ei_index(v_names, v_j))});
  } else {
  return f_add_sinks((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_collect_sinks(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return f_collect_sinks((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_sinks((const Value[]){v_names, v_mods, ei_int(0), v_acc})});
  }
  else {
  return f_collect_sinks((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_all_nullary(const Value *argv) {
  (void)argv;
  Value v_ptypess = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ptypess)))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(ei_eq(ei_len(ei_index(v_ptypess, v_i)), ei_int(0)))) {
  return f_all_nullary((const Value[]){v_ptypess, ei_add(v_i, ei_int(1))});
  } else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_quoted_join(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(f_cstr((const Value[]){ei_index(v_xs, v_i)}), f_quoted_join((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  } else {
  return ei_add(ei_add(ei_str(", "), f_cstr((const Value[]){ei_index(v_xs, v_i)})), f_quoted_join((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  }
  }
  return ei_unit();
}
Value f_emit_domains(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  if (ei_truthy(f_all_nullary((const Value[]){v_ptypes, ei_int(0)}))) {
  return f_emit_domains((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_add(ei_add(ei_add(ei_add(ei_add(v_acc, ei_str("static const char *const ")), v_tname), ei_str("_domain[] = { ")), f_quoted_join((const Value[]){v_vnames, ei_int(0)})), ei_str(" };\n"))});
  } else {
  return f_emit_domains((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  else {
  return f_emit_domains((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_has_type(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_bool(0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_vn = ei_payload(_m, 1);
    Value v_pt = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_t, v_tname))) {
  return ei_bool(1);
  } else {
  return f_has_type((const Value[]){v_ss, v_tname, ei_add(v_i, ei_int(1))});
  }
  }
  else {
  return f_has_type((const Value[]){v_ss, v_tname, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_get_vnames(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_list(0, 0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_vn = ei_payload(_m, 1);
    Value v_pt = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_t, v_tname))) {
  return v_vn;
  } else {
  return f_get_vnames((const Value[]){v_ss, v_tname, ei_add(v_i, ei_int(1))});
  }
  }
  else {
  return f_get_vnames((const Value[]){v_ss, v_tname, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_get_ptypes(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_list(0, 0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_vn = ei_payload(_m, 1);
    Value v_pt = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_t, v_tname))) {
  return v_pt;
  } else {
  return f_get_ptypes((const Value[]){v_ss, v_tname, ei_add(v_i, ei_int(1))});
  }
  }
  else {
  return f_get_ptypes((const Value[]){v_ss, v_tname, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_is_closed(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_seen = argv[2];
  if (ei_truthy(f_includes((const Value[]){v_seen, v_tname}))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(f_has_type((const Value[]){v_ss, v_tname, ei_int(0)}))) {
  return f_variants_closed((const Value[]){v_ss, f_get_ptypes((const Value[]){v_ss, v_tname, ei_int(0)}), ei_int(0), ei_append(v_seen, v_tname)});
  } else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_variants_closed(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_ptypess = argv[1];
  Value v_i = argv[2];
  Value v_seen = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ptypess)))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(f_payloads_closed((const Value[]){v_ss, ei_index(v_ptypess, v_i), ei_int(0), v_seen}))) {
  return f_variants_closed((const Value[]){v_ss, v_ptypess, ei_add(v_i, ei_int(1)), v_seen});
  } else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_payloads_closed(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_pl = argv[1];
  Value v_j = argv[2];
  Value v_seen = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_pl)))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(f_is_closed((const Value[]){v_ss, ei_index(v_pl, v_j), v_seen}))) {
  return f_payloads_closed((const Value[]){v_ss, v_pl, ei_add(v_j, ei_int(1)), v_seen});
  } else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_payload_roots(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  if (ei_truthy(f_all_nullary((const Value[]){v_ptypes, ei_int(0)}))) {
  return f_payload_roots((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  if (ei_truthy(f_is_closed((const Value[]){v_ss, v_tname, ei_list(0, 0)}))) {
  return f_payload_roots((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_tname)});
  } else {
  return f_payload_roots((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  else {
  return f_payload_roots((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_desc_set(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  if (ei_truthy(f_all_nullary((const Value[]){v_ptypes, ei_int(0)}))) {
  return f_desc_set((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  if (ei_truthy(f_is_closed((const Value[]){v_ss, v_tname, ei_list(0, 0)}))) {
  return f_desc_set((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_closure((const Value[]){v_ss, v_tname, v_acc})});
  } else {
  return f_desc_set((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  else {
  return f_desc_set((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_add_closure(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_tname = argv[1];
  Value v_set = argv[2];
  if (ei_truthy(f_includes((const Value[]){v_set, v_tname}))) {
  return v_set;
  } else {
  return f_add_variants((const Value[]){v_ss, f_get_ptypes((const Value[]){v_ss, v_tname, ei_int(0)}), ei_int(0), ei_append(v_set, v_tname)});
  }
  return ei_unit();
}
Value f_add_variants(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_ptypess = argv[1];
  Value v_i = argv[2];
  Value v_set = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ptypess)))) {
  return v_set;
  } else {
  return f_add_variants((const Value[]){v_ss, v_ptypess, ei_add(v_i, ei_int(1)), f_add_payloads((const Value[]){v_ss, ei_index(v_ptypess, v_i), ei_int(0), v_set})});
  }
  return ei_unit();
}
Value f_add_payloads(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_pl = argv[1];
  Value v_j = argv[2];
  Value v_set = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_pl)))) {
  return v_set;
  } else {
  return f_add_payloads((const Value[]){v_ss, v_pl, ei_add(v_j, ei_int(1)), f_add_closure((const Value[]){v_ss, ei_index(v_pl, v_j), v_set})});
  }
  return ei_unit();
}
Value f_emit_fwds(const Value *argv) {
  (void)argv;
  Value v_set = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_set)))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_add(ei_str("static const EiType "), ei_index(v_set, v_i)), ei_str("_type;\n")), f_emit_fwds((const Value[]){v_set, ei_add(v_i, ei_int(1))}));
  }
  return ei_unit();
}
Value f_ptype_refs(const Value *argv) {
  (void)argv;
  Value v_pl = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_pl)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(ei_add(ei_add(ei_str("&"), ei_index(v_pl, v_i)), ei_str("_type")), f_ptype_refs((const Value[]){v_pl, ei_add(v_i, ei_int(1))}));
  } else {
  return ei_add(ei_add(ei_add(ei_str(", &"), ei_index(v_pl, v_i)), ei_str("_type")), f_ptype_refs((const Value[]){v_pl, ei_add(v_i, ei_int(1))}));
  }
  }
  return ei_unit();
}
Value f_arg_arrays(const Value *argv) {
  (void)argv;
  Value v_tname = argv[0];
  Value v_vnames = argv[1];
  Value v_ptypess = argv[2];
  Value v_i = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_vnames)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(ei_len(ei_index(v_ptypess, v_i)), ei_int(0)))) {
  return f_arg_arrays((const Value[]){v_tname, v_vnames, v_ptypess, ei_add(v_i, ei_int(1))});
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("static const EiType *const "), v_tname), ei_str("_")), ei_index(v_vnames, v_i)), ei_str("_args[] = { ")), f_ptype_refs((const Value[]){ei_index(v_ptypess, v_i), ei_int(0)})), ei_str(" };\n")), f_arg_arrays((const Value[]){v_tname, v_vnames, v_ptypess, ei_add(v_i, ei_int(1))}));
  }
  }
  return ei_unit();
}
Value f_variant_rows(const Value *argv) {
  (void)argv;
  Value v_tname = argv[0];
  Value v_vnames = argv[1];
  Value v_ptypess = argv[2];
  Value v_i = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_vnames)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(ei_len(ei_index(v_ptypess, v_i)), ei_int(0)))) {
  return ei_add(ei_add(ei_add(ei_str("{ "), f_cstr((const Value[]){ei_index(v_vnames, v_i)})), ei_str(", 0, 0 }, ")), f_variant_rows((const Value[]){v_tname, v_vnames, v_ptypess, ei_add(v_i, ei_int(1))}));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("{ "), f_cstr((const Value[]){ei_index(v_vnames, v_i)})), ei_str(", ")), f_int_str((const Value[]){ei_len(ei_index(v_ptypess, v_i))})), ei_str(", ")), v_tname), ei_str("_")), ei_index(v_vnames, v_i)), ei_str("_args }, ")), f_variant_rows((const Value[]){v_tname, v_vnames, v_ptypess, ei_add(v_i, ei_int(1))}));
  }
  }
  return ei_unit();
}
Value f_emit_descs(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_set = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_set)))) {
  return ei_str("");
  } else {
  Value v_tname = ei_index(v_set, v_i);
  Value v_vnames = f_get_vnames((const Value[]){v_ss, v_tname, ei_int(0)});
  Value v_ptypess = f_get_ptypes((const Value[]){v_ss, v_tname, ei_int(0)});
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(f_arg_arrays((const Value[]){v_tname, v_vnames, v_ptypess, ei_int(0)}), ei_str("static const EiVariant ")), v_tname), ei_str("_vs[] = { ")), f_variant_rows((const Value[]){v_tname, v_vnames, v_ptypess, ei_int(0)})), ei_str("};\n")), ei_str("static const EiType ")), v_tname), ei_str("_type = { ")), f_int_str((const Value[]){ei_len(v_vnames)})), ei_str(", ")), v_tname), ei_str("_vs };\n")), f_emit_descs((const Value[]){v_ss, v_set, ei_add(v_i, ei_int(1))}));
  }
  return ei_unit();
}
Value f_c_binop(const Value *argv) {
  (void)argv;
  Value v_op = argv[0];
  if (ei_truthy(ei_eq(v_op, ei_str("+")))) {
  return ei_str("ei_add");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("-")))) {
  return ei_str("ei_sub");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("*")))) {
  return ei_str("ei_mul");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("/")))) {
  return ei_str("ei_div");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("==")))) {
  return ei_str("ei_eq");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("!=")))) {
  return ei_str("ei_ne");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("<")))) {
  return ei_str("ei_lt");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("<=")))) {
  return ei_str("ei_le");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str(">")))) {
  return ei_str("ei_gt");
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str(">=")))) {
  return ei_str("ei_ge");
  } else {
  return ei_str("ei_add");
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
  return ei_unit();
}
Value f_dec_pad4(const Value *argv) {
  (void)argv;
  Value v_fp = argv[0];
  if (ei_truthy(ei_ge(ei_len(v_fp), ei_int(4)))) {
  return ei_substring(v_fp, ei_int(0), ei_int(4));
  } else {
  return f_dec_pad4((const Value[]){ei_add(v_fp, ei_str("0"))});
  }
  return ei_unit();
}
Value f_dec_strip0(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  if (ei_truthy(ei_le(ei_len(v_s), ei_int(1)))) {
  return v_s;
  } else {
  if (ei_truthy(ei_eq(f_char_at((const Value[]){v_s, ei_int(0)}), ei_str("0")))) {
  return f_dec_strip0((const Value[]){ei_substring(v_s, ei_int(1), ei_len(v_s))});
  } else {
  return v_s;
  }
  }
  return ei_unit();
}
Value f_dec_scaled(const Value *argv) {
  (void)argv;
  Value v_v = argv[0];
  Value v_dot = ei_index_of(v_v, ei_str("."));
  return f_dec_strip0((const Value[]){ei_add(ei_substring(v_v, ei_int(0), v_dot), f_dec_pad4((const Value[]){ei_substring(v_v, ei_add(v_dot, ei_int(1)), ei_len(v_v))}))});
  return ei_unit();
}
Value f_gen_expr(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cx = argv[1];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("ei_int("), v_v), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("ei_dec("), f_dec_scaled((const Value[]){v_v})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("ei_str("), f_cstr((const Value[]){v_sv})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  if (ei_truthy(ei_eq(v_bv, ei_str("true")))) {
  return ei_str("ei_bool(1)");
  } else {
  return ei_str("ei_bool(0)");
  }
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  if (ei_truthy(f_is_variant((const Value[]){v_nm}))) {
  return ei_add(ei_add(ei_str("ei_enum("), f_cstr((const Value[]){v_nm})), ei_str(")"));
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_cx, "fns"), v_nm}))) {
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_fn("), f_cstr((const Value[]){v_nm})), ei_str(", (void*)f_")), v_nm), ei_str(")"));
  } else {
  return ei_add(ei_str("v_"), v_nm);
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_op, ei_str("and")))) {
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_bool(ei_truthy("), f_gen_expr((const Value[]){v_l, v_cx})), ei_str(") && ei_truthy(")), f_gen_expr((const Value[]){v_r, v_cx})), ei_str("))"));
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("or")))) {
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_bool(ei_truthy("), f_gen_expr((const Value[]){v_l, v_cx})), ei_str(") || ei_truthy(")), f_gen_expr((const Value[]){v_r, v_cx})), ei_str("))"));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(f_c_binop((const Value[]){v_op}), ei_str("(")), f_gen_expr((const Value[]){v_l, v_cx})), ei_str(", ")), f_gen_expr((const Value[]){v_r, v_cx})), ei_str(")"));
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  if (ei_truthy(f_is_variant((const Value[]){v_nm}))) {
  if (ei_truthy(ei_eq(ei_len(v_ar), ei_int(0)))) {
  return ei_add(ei_add(ei_str("ei_enum("), f_cstr((const Value[]){v_nm})), ei_str(")"));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("ei_enumv("), f_cstr((const Value[]){v_nm})), ei_str(", (Value[]){")), f_gen_arglist((const Value[]){v_ar, ei_int(0), v_cx})), ei_str("}, ")), f_int_str((const Value[]){ei_len(v_ar)})), ei_str(")"));
  }
  } else {
  return f_gen_callexpr((const Value[]){v_nm, v_ar, v_cx});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(ei_len(v_fnames), ei_int(0)))) {
  return ei_str("ei_rec(0, 0, 0)");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("ei_rec((const char*[]){"), f_quoted_join((const Value[]){v_fnames, ei_int(0)})), ei_str("}, (Value[]){")), f_gen_arglist((const Value[]){v_fvals, ei_int(0), v_cx})), ei_str("}, ")), f_int_str((const Value[]){ei_len(v_fnames)})), ei_str(")"));
  }
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_field("), f_gen_expr((const Value[]){v_rec, v_cx})), ei_str(", ")), f_cstr((const Value[]){v_fname})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  if (ei_truthy(ei_eq(ei_len(v_elems), ei_int(0)))) {
  return ei_str("ei_list(0, 0)");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_list((Value[]){"), f_gen_arglist((const Value[]){v_elems, ei_int(0), v_cx})), ei_str("}, ")), f_int_str((const Value[]){ei_len(v_elems)})), ei_str(")"));
  }
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_index("), f_gen_expr((const Value[]){v_cont, v_cx})), ei_str(", ")), f_gen_expr((const Value[]){v_idx, v_cx})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  if (ei_truthy(ei_eq(ei_len(v_kexprs), ei_int(0)))) {
  return ei_str("ei_map(0, 0, 0)");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("ei_map((Value[]){"), f_gen_arglist((const Value[]){v_kexprs, ei_int(0), v_cx})), ei_str("}, (Value[]){")), f_gen_arglist((const Value[]){v_vexprs, ei_int(0), v_cx})), ei_str("}, ")), f_int_str((const Value[]){ei_len(v_kexprs)})), ei_str(")"));
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("ei_fetch("), f_cstr((const Value[]){v_src})), ei_str(")"));
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  if (ei_truthy(f_includes((const Value[]){ei_field(v_cx, "payload_types"), v_ty}))) {
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_extract_typed("), f_gen_expr((const Value[]){v_e, v_cx})), ei_str(", &")), v_ty), ei_str("_type)"));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("ei_extract("), f_gen_expr((const Value[]){v_e, v_cx})), ei_str(", ")), v_ty), ei_str("_domain, (int)(sizeof(")), v_ty), ei_str("_domain)/sizeof(*")), v_ty), ei_str("_domain)))"));
  }
  }
  else {
  return ei_str("ei_unit() /* expr Phase 2 */");
  }
  }
  return ei_unit();
}
Value f_call_args(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_cx = argv[1];
  if (ei_truthy(ei_eq(ei_len(v_ar), ei_int(0)))) {
  return ei_str("0");
  } else {
  return ei_add(ei_add(ei_str("(const Value[]){"), f_gen_arglist((const Value[]){v_ar, ei_int(0), v_cx})), ei_str("}"));
  }
  return ei_unit();
}
Value f_is_builtin_c(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  return ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_nm, ei_str("len"))) || ei_truthy(ei_eq(v_nm, ei_str("append"))))) || ei_truthy(ei_eq(v_nm, ei_str("has_key"))))) || ei_truthy(ei_eq(v_nm, ei_str("get_or"))))) || ei_truthy(ei_eq(v_nm, ei_str("keys"))))) || ei_truthy(ei_eq(v_nm, ei_str("values"))))) || ei_truthy(ei_eq(v_nm, ei_str("substring"))))) || ei_truthy(ei_eq(v_nm, ei_str("index_of"))))) || ei_truthy(ei_eq(v_nm, ei_str("contains"))))) || ei_truthy(ei_eq(v_nm, ei_str("starts_with"))))) || ei_truthy(ei_eq(v_nm, ei_str("ends_with"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_upper"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_lower"))))) || ei_truthy(ei_eq(v_nm, ei_str("trim"))))) || ei_truthy(ei_eq(v_nm, ei_str("replace"))))) || ei_truthy(ei_eq(v_nm, ei_str("split"))))) || ei_truthy(ei_eq(v_nm, ei_str("loadSource"))))) || ei_truthy(ei_eq(v_nm, ei_str("abs"))))) || ei_truthy(ei_eq(v_nm, ei_str("min"))))) || ei_truthy(ei_eq(v_nm, ei_str("max"))))) || ei_truthy(ei_eq(v_nm, ei_str("mod"))))) || ei_truthy(ei_eq(v_nm, ei_str("concat"))))) || ei_truthy(ei_eq(v_nm, ei_str("writeFile"))))) || ei_truthy(ei_eq(v_nm, ei_str("listDir"))))) || ei_truthy(ei_eq(v_nm, ei_str("makeDir"))))) || ei_truthy(ei_eq(v_nm, ei_str("fileExists"))))) || ei_truthy(ei_eq(v_nm, ei_str("readPath"))))) || ei_truthy(ei_eq(v_nm, ei_str("getEnv"))))) || ei_truthy(ei_eq(v_nm, ei_str("runCmd"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_dec"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_int"))));
  return ei_unit();
}
Value f_gen_callexpr(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_cx = argv[2];
  if (ei_truthy(f_is_builtin_c((const Value[]){v_nm}))) {
  return ei_add(ei_add(ei_add(ei_add(ei_str("ei_"), v_nm), ei_str("(")), f_gen_arglist((const Value[]){v_ar, ei_int(0), v_cx})), ei_str(")"));
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_cx, "fns"), v_nm}))) {
  return ei_add(ei_add(ei_add(ei_add(ei_str("f_"), v_nm), ei_str("(")), f_call_args((const Value[]){v_ar, v_cx})), ei_str(")"));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("ei_call(v_"), v_nm), ei_str(", ")), f_call_args((const Value[]){v_ar, v_cx})), ei_str(", ")), f_int_str((const Value[]){ei_len(v_ar)})), ei_str(")"));
  }
  }
  return ei_unit();
}
Value f_gen_arglist(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(f_gen_expr((const Value[]){ei_index(v_ar, v_i), v_cx}), f_gen_arglist((const Value[]){v_ar, ei_add(v_i, ei_int(1)), v_cx}));
  } else {
  return ei_add(ei_add(ei_str(", "), f_gen_expr((const Value[]){ei_index(v_ar, v_i), v_cx})), f_gen_arglist((const Value[]){v_ar, ei_add(v_i, ei_int(1)), v_cx}));
  }
  }
  return ei_unit();
}
Value f_gen_call_stmt(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_cx = argv[2];
  if (ei_truthy(f_is_builtin_c((const Value[]){v_nm}))) {
  return ei_add(ei_add(ei_str("  "), f_gen_callexpr((const Value[]){v_nm, v_ar, v_cx})), ei_str(";\n"));
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_cx, "sinks"), v_nm}))) {
  if (ei_truthy(ei_eq(ei_len(v_ar), ei_int(0)))) {
  return ei_add(ei_add(ei_str("  ei_effect("), f_cstr((const Value[]){v_nm})), ei_str(", 0, 0);\n"));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("  { Value _args[] = { "), f_gen_arglist((const Value[]){v_ar, ei_int(0), v_cx})), ei_str(" };\n    ei_effect(")), f_cstr((const Value[]){v_nm})), ei_str(", ")), f_int_str((const Value[]){ei_len(v_ar)})), ei_str(", _args); }\n"));
  }
  } else {
  if (ei_truthy(f_is_variant((const Value[]){v_nm}))) {
  return ei_str("  /* enum ctor stmt */\n");
  } else {
  return ei_add(ei_add(ei_str("  "), f_gen_callexpr((const Value[]){v_nm, v_ar, v_cx})), ei_str(";\n"));
  }
  }
  }
  return ei_unit();
}
Value f_gen_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_cx = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  return f_gen_stmts((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_add(v_acc, f_gen_stmt((const Value[]){ei_index(v_ss, v_i), v_cx})), v_cx});
  }
  return ei_unit();
}
Value f_gen_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cx = argv[1];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("  Value v_"), v_nm), ei_str(" = ")), f_gen_expr((const Value[]){v_e, v_cx})), ei_str(";\n"));
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("  v_"), v_nm), ei_str(" = ")), f_gen_expr((const Value[]){v_e, v_cx})), ei_str(";\n"));
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_gen_call_stmt((const Value[]){v_nm, v_ar, v_cx});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return ei_add(ei_add(ei_str("  return "), f_gen_expr((const Value[]){v_e, v_cx})), ei_str(";\n"));
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("  if (ei_truthy("), f_gen_expr((const Value[]){v_c, v_cx})), ei_str(")) {\n")), f_gen_stmts((const Value[]){v_tb, ei_int(0), ei_str(""), v_cx})), ei_str("  } else {\n")), f_gen_stmts((const Value[]){v_eb, ei_int(0), ei_str(""), v_cx})), ei_str("  }\n"));
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_add(ei_add(ei_add(ei_add(ei_str("  while (ei_truthy("), f_gen_expr((const Value[]){v_c, v_cx})), ei_str(")) {\n")), f_gen_stmts((const Value[]){v_wb, ei_int(0), ei_str(""), v_cx})), ei_str("  }\n"));
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_gen_match((const Value[]){v_scrut, v_arms, v_cx});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_gen_stmts((const Value[]){v_bd, ei_int(0), ei_str(""), v_cx});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_gen_stmts((const Value[]){v_bd, ei_int(0), ei_str(""), v_cx});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_gen_stmts((const Value[]){v_bd, ei_int(0), ei_str(""), v_cx});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_gen_stmts((const Value[]){v_bd, ei_int(0), ei_str(""), v_cx});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_gen_binds(const Value *argv) {
  (void)argv;
  Value v_binds = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_binds)))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("    Value v_"), ei_index(v_binds, v_i)), ei_str(" = ei_payload(_m, ")), f_int_str((const Value[]){v_i})), ei_str(");\n")), f_gen_binds((const Value[]){v_binds, ei_add(v_i, ei_int(1))}));
  }
  return ei_unit();
}
Value f_gen_arm(const Value *argv) {
  (void)argv;
  Value v_arm = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  if (ei_truthy(ei_eq(ei_field(v_arm, "pname"), ei_str("_")))) {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(ei_add(ei_str("  if (1) {\n"), f_gen_stmts((const Value[]){ei_field(v_arm, "body"), ei_int(0), ei_str(""), v_cx})), ei_str("  }\n"));
  } else {
  return ei_add(ei_add(ei_str("  else {\n"), f_gen_stmts((const Value[]){ei_field(v_arm, "body"), ei_int(0), ei_str(""), v_cx})), ei_str("  }\n"));
  }
  } else {
  if (ei_truthy(ei_eq(v_i, ei_int(0)))) {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("  if (strcmp(ei_enum_tag(_m), "), f_cstr((const Value[]){ei_field(v_arm, "pname")})), ei_str(") == 0) {\n")), f_gen_binds((const Value[]){ei_field(v_arm, "binds"), ei_int(0)})), f_gen_stmts((const Value[]){ei_field(v_arm, "body"), ei_int(0), ei_str(""), v_cx})), ei_str("  }\n"));
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("  else if (strcmp(ei_enum_tag(_m), "), f_cstr((const Value[]){ei_field(v_arm, "pname")})), ei_str(") == 0) {\n")), f_gen_binds((const Value[]){ei_field(v_arm, "binds"), ei_int(0)})), f_gen_stmts((const Value[]){ei_field(v_arm, "body"), ei_int(0), ei_str(""), v_cx})), ei_str("  }\n"));
  }
  }
  return ei_unit();
}
Value f_gen_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_str("");
  } else {
  return ei_add(f_gen_arm((const Value[]){ei_index(v_arms, v_i), v_i, v_cx}), f_gen_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_cx}));
  }
  return ei_unit();
}
Value f_gen_match(const Value *argv) {
  (void)argv;
  Value v_scrut = argv[0];
  Value v_arms = argv[1];
  Value v_cx = argv[2];
  return ei_add(ei_add(ei_add(ei_add(ei_str("  { Value _m = "), f_gen_expr((const Value[]){v_scrut, v_cx})), ei_str(";\n")), f_gen_arms((const Value[]){v_arms, ei_int(0), v_cx})), ei_str("  }\n"));
  return ei_unit();
}
Value f_collect_fns(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return f_collect_fns((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_fname)});
  }
  else {
  return f_collect_fns((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_unpack_params(const Value *argv) {
  (void)argv;
  Value v_ps = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ps)))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("  Value v_"), ei_index(v_ps, v_i)), ei_str(" = argv[")), f_int_str((const Value[]){v_i})), ei_str("];\n")), f_unpack_params((const Value[]){v_ps, ei_add(v_i, ei_int(1))}));
  }
  return ei_unit();
}
Value f_gen_protos(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return f_gen_protos((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_add(ei_add(ei_add(v_acc, ei_str("Value f_")), v_fname), ei_str("(const Value *argv);\n"))});
  }
  else {
  return f_gen_protos((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_gen_fndefs(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_cx = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return f_gen_fndefs((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(v_acc, ei_str("Value f_")), v_fname), ei_str("(const Value *argv) {\n  (void)argv;\n")), f_unpack_params((const Value[]){v_ps, ei_int(0)})), f_gen_stmts((const Value[]){v_body, ei_int(0), ei_str(""), v_cx})), ei_str("  return ei_unit();\n}\n")), v_cx});
  }
  else {
  return f_gen_fndefs((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_cx});
  }
  }
  }
  return ei_unit();
}
Value f_emit_program(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_cx = ei_rec((const char*[]){"sinks", "fns", "payload_types"}, (Value[]){f_collect_sinks((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_fns((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_payload_roots((const Value[]){v_ss, ei_int(0), ei_list(0, 0)})}, 3);
  Value v_dset = f_desc_set((const Value[]){v_ss, ei_int(0), ei_list(0, 0)});
  Value v_fwds = f_emit_fwds((const Value[]){v_dset, ei_int(0)});
  Value v_doms = f_emit_domains((const Value[]){v_ss, ei_int(0), ei_str("")});
  Value v_descs = f_emit_descs((const Value[]){v_ss, v_dset, ei_int(0)});
  Value v_protos = f_gen_protos((const Value[]){v_ss, ei_int(0), ei_str("")});
  Value v_fns = f_gen_fndefs((const Value[]){v_ss, ei_int(0), ei_str(""), v_cx});
  Value v_body = f_gen_stmts((const Value[]){v_ss, ei_int(0), ei_str(""), v_cx});
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("#include \"eidos_rt.h\"\n"), v_fwds), v_doms), v_descs), v_protos), v_fns), ei_str("static void _ei_top(void) {\n")), v_body), ei_str("}\n")), ei_str("int main(void) {\n  ei_trace_start();\n  ei_run_big_stack(_ei_top);\n  ei_trace_end();\n  return 0;\n}\n"));
  return ei_unit();
}
Value f_prog_stmts_c(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return v_ss;
  }
  else {
  return ei_list((Value[]){v_tree}, 1);
  }
  }
  return ei_unit();
}
Value f_collect_imports_c(const Value *argv) {
  (void)argv;
  Value v_stmts = argv[0];
  Value v_i = argv[1];
  Value v_loaded = argv[2];
  Value v_defs = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_stmts)))) {
  return ei_enumv("IRc", (Value[]){v_loaded, v_defs}, 2);
  } else {
  { Value _m = ei_index(v_stmts, v_i);
  if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_m = ei_payload(_m, 0);
  if (ei_truthy(f_includes((const Value[]){v_loaded, v_m}))) {
  return f_collect_imports_c((const Value[]){v_stmts, ei_add(v_i, ei_int(1)), v_loaded, v_defs});
  } else {
  Value v_modstmts = f_prog_stmts_c((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){ei_loadSource(v_m)})})});
  { Value _m = f_collect_imports_c((const Value[]){v_modstmts, ei_int(0), ei_append(v_loaded, v_m), v_defs});
  if (strcmp(ei_enum_tag(_m), "IRc") == 0) {
    Value v_loaded2 = ei_payload(_m, 0);
    Value v_defs2 = ei_payload(_m, 1);
  return f_collect_imports_c((const Value[]){v_stmts, ei_add(v_i, ei_int(1)), v_loaded2, ei_concat(v_defs2, v_modstmts)});
  }
  }
  }
  }
  else {
  return f_collect_imports_c((const Value[]){v_stmts, ei_add(v_i, ei_int(1)), v_loaded, v_defs});
  }
  }
  }
  return ei_unit();
}
Value f_resolve_all_c(const Value *argv) {
  (void)argv;
  Value v_mainsrc = argv[0];
  Value v_mainstmts = f_prog_stmts_c((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){v_mainsrc})})});
  { Value _m = f_collect_imports_c((const Value[]){v_mainstmts, ei_int(0), ei_list(0, 0), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "IRc") == 0) {
    Value v_loaded = ei_payload(_m, 0);
    Value v_defs = ei_payload(_m, 1);
  return ei_concat(v_defs, v_mainstmts);
  }
  }
  return ei_unit();
}
Value f_compile_c(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  return f_emit_program((const Value[]){f_resolve_all_c((const Value[]){v_src})});
  return ei_unit();
}
static void _ei_top(void) {
  Value v_src = ei_loadSource(ei_str("input.eide"));
  Value v_c = f_compile_c((const Value[]){v_src});
  { Value _args[] = { v_c };
    ei_effect("emit", 1, _args); }
}
int main(void) {
  ei_trace_start();
  ei_run_big_stack(_ei_top);
  ei_trace_end();
  return 0;
}
