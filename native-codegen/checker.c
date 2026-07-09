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
Value f_is_effect_mods(const Value *argv);
Value f_add_sinks(const Value *argv);
Value f_collect_sinks(const Value *argv);
Value f_add_inputs(const Value *argv);
Value f_collect_inputs(const Value *argv);
Value f_is_priv_class(const Value *argv);
Value f_is_sink(const Value *argv);
Value f_is_irrev(const Value *argv);
Value f_add_irrev(const Value *argv);
Value f_collect_irrev(const Value *argv);
Value f_mods_kind(const Value *argv);
Value f_add_kinds(const Value *argv);
Value f_collect_kinds(const Value *argv);
Value f_find_allow(const Value *argv);
Value f_has_allow(const Value *argv);
Value f_kind_bad(const Value *argv);
Value f_intersect(const Value *argv);
Value f_caps_bad(const Value *argv);
Value f_b2i(const Value *argv);
Value f_without(const Value *argv);
Value f_without_prefix(const Value *argv);
Value f_taint_of(const Value *argv);
Value f_taint_any(const Value *argv);
Value f_call_flows_tainted(const Value *argv);
Value f_is_straight(const Value *argv);
Value f_straight_ret(const Value *argv);
Value f_flow_params(const Value *argv);
Value f_add_flowset(const Value *argv);
Value f_build_flowset(const Value *argv);
Value f_pos_leaks(const Value *argv);
Value f_call_leaks(const Value *argv);
Value f_args_leak(const Value *argv);
Value f_expr_leaks(const Value *argv);
Value f_leak_bind(const Value *argv);
Value f_arms_leak(const Value *argv);
Value f_leak_body(const Value *argv);
Value f_leak_params(const Value *argv);
Value f_build_leakset(const Value *argv);
Value f_build_leakset_fix(const Value *argv);
Value f_build_aleak(const Value *argv);
Value f_leak_pos_bad(const Value *argv);
Value f_leak_bad(const Value *argv);
Value f_leak_bad_list(const Value *argv);
Value f_arms_ret_tainted(const Value *argv);
Value f_body_ret_tainted(const Value *argv);
Value f_build_aret(const Value *argv);
Value f_build_aret_fix(const Value *argv);
Value f_is_fnval(const Value *argv);
Value f_add_uniq(const Value *argv);
Value f_arg_fnval(const Value *argv);
Value f_prop_params(const Value *argv);
Value f_fvars_expr(const Value *argv);
Value f_fvars_exprs(const Value *argv);
Value f_fvars_arms(const Value *argv);
Value f_fvars_stmts(const Value *argv);
Value f_build_fvars_fix(const Value *argv);
Value f_build_smap(const Value *argv);
Value f_is_container_expr(const Value *argv);
Value f_add_fields(const Value *argv);
Value f_copy_fields(const Value *argv);
Value f_bind(const Value *argv);
Value f_expr_bad(const Value *argv);
Value f_expr_bad_list(const Value *argv);
Value f_check_stmts(const Value *argv);
Value f_check_arms(const Value *argv);
Value f_find_fn_params(const Value *argv);
Value f_find_fn_body(const Value *argv);
Value f_bind_params(const Value *argv);
Value f_tainted_globals(const Value *argv);
Value f_set_minus(const Value *argv);
Value f_fnbody_bad(const Value *argv);
Value f_first_bl(const Value *argv);
Value f_check_stmt(const Value *argv);
Value f_check_program(const Value *argv);
Value f_cost_inf(const Value *argv);
Value f_imax(const Value *argv);
Value f_dig_val(const Value *argv);
Value f_parse_int(const Value *argv);
Value f_parse_int_loop(const Value *argv);
Value f_mods_cost(const Value *argv);
Value f_add_costs(const Value *argv);
Value f_collect_costs(const Value *argv);
Value f_collect_fnames(const Value *argv);
Value f_collect_fbodies(const Value *argv);
Value f_find_budget(const Value *argv);
Value f_cost_expr(const Value *argv);
Value f_cost_expr_list(const Value *argv);
Value f_cost_call(const Value *argv);
Value f_max_arms(const Value *argv);
Value f_cost_stmt(const Value *argv);
Value f_cost_stmts(const Value *argv);
Value f_cost_check(const Value *argv);
Value f_imin(const Value *argv);
Value f_mods_creq(const Value *argv);
Value f_add_creq(const Value *argv);
Value f_collect_creq(const Value *argv);
Value f_hundreds(const Value *argv);
Value f_cret_lookup(const Value *argv);
Value f_cret_arms(const Value *argv);
Value f_tail_from(const Value *argv);
Value f_cret_body(const Value *argv);
Value f_build_cret(const Value *argv);
Value f_cret_eq(const Value *argv);
Value f_build_cret_fix(const Value *argv);
Value f_conf_of(const Value *argv);
Value f_conf_min_list(const Value *argv);
Value f_conf_flow_min(const Value *argv);
Value f_conf_args_bad(const Value *argv);
Value f_req_of(const Value *argv);
Value f_conf_stmt(const Value *argv);
Value f_conf_arms(const Value *argv);
Value f_conf_stmts(const Value *argv);
Value f_conf_check(const Value *argv);
Value f_prog_stmts(const Value *argv);
Value f_collect_imports(const Value *argv);
Value f_resolve_all(const Value *argv);
Value f_wf_builtin(const Value *argv);
Value f_wf_decl_arms(const Value *argv);
Value f_wf_decl_stmts(const Value *argv);
Value f_wf_known(const Value *argv);
Value f_wf_call(const Value *argv);
Value f_wf_exprs(const Value *argv);
Value f_wf_expr(const Value *argv);
Value f_wf_arms(const Value *argv);
Value f_wf_stmts(const Value *argv);
Value f_wf_stmt(const Value *argv);
Value f_wellformed(const Value *argv);
Value f_tc_btype(const Value *argv);
Value f_tc_isrec(const Value *argv);
Value f_tc_islist(const Value *argv);
Value f_tc_coarse(const Value *argv);
Value f_tc_rec_has(const Value *argv);
Value f_tc_rec_ftype(const Value *argv);
Value f_tc_list_elem(const Value *argv);
Value f_tc_disp(const Value *argv);
Value f_tc_recstr_s(const Value *argv);
Value f_tc_recstr_e(const Value *argv);
Value f_tc_allsame(const Value *argv);
Value f_tc_listty(const Value *argv);
Value f_tc_shallow(const Value *argv);
Value f_tc_collect_arms(const Value *argv);
Value f_tc_collect(const Value *argv);
Value f_tc_refine(const Value *argv);
Value f_tc_vtype(const Value *argv);
Value f_tc_fnret_lookup(const Value *argv);
Value f_tc_agree(const Value *argv);
Value f_tc_rets_arms(const Value *argv);
Value f_tc_rets(const Value *argv);
Value f_tc_fnret(const Value *argv);
Value f_tc_fnrets(const Value *argv);
Value f_tc_etype(const Value *argv);
Value f_tc_at(const Value *argv);
Value f_tc_bin(const Value *argv);
Value f_tc_exprs(const Value *argv);
Value f_tc_expr(const Value *argv);
Value f_tc_arms(const Value *argv);
Value f_tc_stmts(const Value *argv);
Value f_tc_scope(const Value *argv);
Value f_tc_stmt(const Value *argv);
Value f_typecheck(const Value *argv);
Value f_ex_typemap(const Value *argv);
Value f_ex_variants(const Value *argv);
Value f_ex_extract_ty(const Value *argv);
Value f_ex_binds_arms(const Value *argv);
Value f_ex_binds(const Value *argv);
Value f_ex_vtype(const Value *argv);
Value f_ex_has_wild(const Value *argv);
Value f_ex_arm_has(const Value *argv);
Value f_ex_first_missing(const Value *argv);
Value f_ex_match(const Value *argv);
Value f_ex_arms_walk(const Value *argv);
Value f_ex_stmt(const Value *argv);
Value f_ex_stmts(const Value *argv);
Value f_ex_scope(const Value *argv);
Value f_exhaustive(const Value *argv);
Value f_pg_punct(const Value *argv);
Value f_pg_str(const Value *argv);
Value f_pg_count_nl(const Value *argv);
Value f_pg_at(const Value *argv);
Value f_pg_scan(const Value *argv);
Value f_parse_gate(const Value *argv);
Value f_wf_line(const Value *argv);
Value f_wf_qname(const Value *argv);
Value f_wf_with_line(const Value *argv);
Value f_wf_locate(const Value *argv);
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
  if (ei_truthy(ei_eq(f_tok_val((const Value[]){v_toks, ei_add(v_i, ei_int(1))}), ei_str(".")))) {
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
Value f_is_effect_mods(const Value *argv) {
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
  if (ei_truthy(f_is_effect_mods((const Value[]){ei_index(v_mods, v_j)}))) {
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
Value f_add_inputs(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_names)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_index(v_mods, v_j), ei_str("input")}))) {
  return f_add_inputs((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), ei_append(v_acc, ei_index(v_names, v_j))});
  } else {
  return f_add_inputs((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_collect_inputs(const Value *argv) {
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
  return f_collect_inputs((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_inputs((const Value[]){v_names, v_mods, ei_int(0), v_acc})});
  }
  else {
  return f_collect_inputs((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_is_priv_class(const Value *argv) {
  (void)argv;
  Value v_ctx = argv[0];
  return ei_bool(ei_truthy(ei_eq(v_ctx, ei_str("priv"))) || ei_truthy(ei_eq(v_ctx, ei_str("commit"))));
  return ei_unit();
}
Value f_is_sink(const Value *argv) {
  (void)argv;
  Value v_name = argv[0];
  Value v_env = argv[1];
  return f_includes((const Value[]){ei_field(v_env, "sinks"), v_name});
  return ei_unit();
}
Value f_is_irrev(const Value *argv) {
  (void)argv;
  Value v_name = argv[0];
  Value v_env = argv[1];
  return f_includes((const Value[]){ei_field(v_env, "irrev"), v_name});
  return ei_unit();
}
Value f_add_irrev(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_names)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_index(v_mods, v_j), ei_str("irreversible")}))) {
  return f_add_irrev((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), ei_append(v_acc, ei_index(v_names, v_j))});
  } else {
  return f_add_irrev((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_collect_irrev(const Value *argv) {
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
  return f_collect_irrev((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_irrev((const Value[]){v_names, v_mods, ei_int(0), v_acc})});
  }
  else {
  return f_collect_irrev((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_mods_kind(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_mods)))) {
  return ei_str("effect");
  } else {
  if (ei_truthy(ei_eq(ei_index(v_mods, v_i), ei_str(":kind")))) {
  return ei_index(v_mods, ei_add(v_i, ei_int(1)));
  } else {
  return f_mods_kind((const Value[]){v_mods, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_add_kinds(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_names)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_is_effect_mods((const Value[]){ei_index(v_mods, v_j)}))) {
  return f_add_kinds((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), ei_append(v_acc, f_mods_kind((const Value[]){ei_index(v_mods, v_j), ei_int(0)}))});
  } else {
  return f_add_kinds((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_collect_kinds(const Value *argv) {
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
  return f_collect_kinds((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_kinds((const Value[]){v_names, v_mods, ei_int(0), v_acc})});
  }
  else {
  return f_collect_kinds((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_find_allow(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_list(0, 0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return v_kinds;
  }
  else {
  return f_find_allow((const Value[]){v_ss, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_has_allow(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_bool(0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_bool(1);
  }
  else {
  return f_has_allow((const Value[]){v_ss, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_kind_bad(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_env = argv[1];
  if (ei_truthy(ei_field(v_env, "haspolicy"))) {
  Value v_ki = f_find_index((const Value[]){ei_field(v_env, "sinks"), v_nm});
  if (ei_truthy(ei_ge(v_ki, ei_int(0)))) {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_env, "allowed"), ei_index(ei_field(v_env, "kinds"), v_ki)}))) {
  return ei_int(0);
  } else {
  return ei_int(1);
  }
  } else {
  return ei_int(0);
  }
  } else {
  return ei_int(0);
  }
  return ei_unit();
}
Value f_intersect(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_a)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_includes((const Value[]){v_b, ei_index(v_a, v_i)}))) {
  return f_intersect((const Value[]){v_a, v_b, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_a, v_i))});
  } else {
  return f_intersect((const Value[]){v_a, v_b, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_caps_bad(const Value *argv) {
  (void)argv;
  Value v_caps = argv[0];
  Value v_i = argv[1];
  Value v_env = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_caps)))) {
  return ei_int(0);
  } else {
  return ei_add(f_b2i((const Value[]){ei_eq(f_includes((const Value[]){ei_field(v_env, "sinks"), ei_index(v_caps, v_i)}), ei_bool(0))}), f_caps_bad((const Value[]){v_caps, ei_add(v_i, ei_int(1)), v_env}));
  }
  return ei_unit();
}
Value f_b2i(const Value *argv) {
  (void)argv;
  Value v_x = argv[0];
  if (ei_truthy(v_x)) {
  return ei_int(1);
  } else {
  return ei_int(0);
  }
  return ei_unit();
}
Value f_without(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_eq(ei_index(v_xs, v_i), v_nm))) {
  return f_without((const Value[]){v_xs, v_nm, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  return f_without((const Value[]){v_xs, v_nm, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, v_i))});
  }
  }
  return ei_unit();
}
Value f_without_prefix(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_prefix = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_starts_with(ei_index(v_xs, v_i), v_prefix))) {
  return f_without_prefix((const Value[]){v_xs, v_prefix, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  return f_without_prefix((const Value[]){v_xs, v_prefix, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, v_i))});
  }
  }
  return ei_unit();
}
Value f_taint_of(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_ft = argv[2];
  Value v_rt = argv[3];
  Value v_smap = argv[4];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return ei_bool(1);
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return f_includes((const Value[]){v_tnt, v_nm});
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  if (ei_truthy(f_includes((const Value[]){ei_field(v_smap, "fvars"), v_nm}))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_smap, "inputs"), v_nm}))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_smap, "aret"), v_nm}))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_smap, "names"), v_nm}))) {
  return f_call_flows_tainted((const Value[]){v_ar, v_nm, ei_int(0), v_tnt, v_ft, v_rt, v_smap});
  } else {
  return f_taint_any((const Value[]){v_ar, v_tnt, v_ft, v_rt, v_smap, ei_int(0)});
  }
  }
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_bool(ei_truthy(f_taint_of((const Value[]){v_l, v_tnt, v_ft, v_rt, v_smap})) || ei_truthy(f_taint_of((const Value[]){v_r, v_tnt, v_ft, v_rt, v_smap})));
  }
  else if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e2 = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_taint_any((const Value[]){v_fvals, v_tnt, v_ft, v_rt, v_smap, ei_int(0)});
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  Value v_rn = f_var_name((const Value[]){v_rec});
  if (ei_truthy(ei_bool(ei_truthy(ei_ne(v_rn, ei_str(""))) && ei_truthy(f_includes((const Value[]){v_rt, v_rn}))))) {
  return f_includes((const Value[]){v_ft, ei_add(ei_add(v_rn, ei_str("#")), v_fname)});
  } else {
  return f_taint_of((const Value[]){v_rec, v_tnt, v_ft, v_rt, v_smap});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_taint_any((const Value[]){v_elems, v_tnt, v_ft, v_rt, v_smap, ei_int(0)});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_bool(ei_truthy(f_taint_any((const Value[]){v_kexprs, v_tnt, v_ft, v_rt, v_smap, ei_int(0)})) || ei_truthy(f_taint_any((const Value[]){v_vexprs, v_tnt, v_ft, v_rt, v_smap, ei_int(0)})));
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_bool(ei_truthy(f_taint_of((const Value[]){v_cont, v_tnt, v_ft, v_rt, v_smap})) || ei_truthy(f_taint_of((const Value[]){v_idx, v_tnt, v_ft, v_rt, v_smap})));
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_taint_any(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_tnt = argv[1];
  Value v_ft = argv[2];
  Value v_rt = argv[3];
  Value v_smap = argv[4];
  Value v_i = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(f_taint_of((const Value[]){ei_index(v_ar, v_i), v_tnt, v_ft, v_rt, v_smap}))) {
  return ei_bool(1);
  } else {
  return f_taint_any((const Value[]){v_ar, v_tnt, v_ft, v_rt, v_smap, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_call_flows_tainted(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_tnt = argv[3];
  Value v_ft = argv[4];
  Value v_rt = argv[5];
  Value v_smap = argv[6];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(ei_bool(ei_truthy(f_includes((const Value[]){ei_field(v_smap, "flowset"), ei_add(ei_add(v_nm, ei_str("#")), v_i)})) && ei_truthy(f_taint_of((const Value[]){ei_index(v_ar, v_i), v_tnt, v_ft, v_rt, v_smap}))))) {
  return ei_bool(1);
  } else {
  return f_call_flows_tainted((const Value[]){v_ar, v_nm, ei_add(v_i, ei_int(1)), v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return ei_unit();
}
Value f_is_straight(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_bool(1);
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_is_straight((const Value[]){v_body, ei_add(v_i, ei_int(1))});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_is_straight((const Value[]){v_body, ei_add(v_i, ei_int(1))});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_is_straight((const Value[]){v_body, ei_add(v_i, ei_int(1))});
  }
  else {
  return ei_bool(0);
  }
  }
  }
  return ei_unit();
}
Value f_straight_ret(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_bool(0);
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return ei_bool(ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es})) || ei_truthy(f_straight_ret((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es})));
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)});
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))) {
  return f_straight_ret((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_cl, v_nm), v_es});
  } else {
  return f_straight_ret((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)});
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))) {
  return f_straight_ret((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_cl, v_nm), v_es});
  } else {
  return f_straight_ret((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cl, v_es});
  }
  }
  else {
  return f_straight_ret((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_flow_params(const Value *argv) {
  (void)argv;
  Value v_params = argv[0];
  Value v_body = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  Value v_es = argv[4];
  if (ei_truthy(ei_ge(v_j, ei_len(v_params)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_straight_ret((const Value[]){v_body, ei_int(0), ei_list((Value[]){ei_index(v_params, v_j)}, 1), v_es}))) {
  return f_flow_params((const Value[]){v_params, v_body, ei_add(v_j, ei_int(1)), ei_append(v_acc, ei_index(v_params, v_j)), v_es});
  } else {
  return f_flow_params((const Value[]){v_params, v_body, ei_add(v_j, ei_int(1)), v_acc, v_es});
  }
  }
  return ei_unit();
}
Value f_add_flowset(const Value *argv) {
  (void)argv;
  Value v_fn2 = argv[0];
  Value v_params = argv[1];
  Value v_flows = argv[2];
  Value v_p = argv[3];
  Value v_acc = argv[4];
  if (ei_truthy(ei_ge(v_p, ei_len(v_params)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_includes((const Value[]){v_flows, ei_index(v_params, v_p)}))) {
  return f_add_flowset((const Value[]){v_fn2, v_params, v_flows, ei_add(v_p, ei_int(1)), ei_append(v_acc, ei_add(ei_add(v_fn2, ei_str("#")), v_p))});
  } else {
  return f_add_flowset((const Value[]){v_fn2, v_params, v_flows, ei_add(v_p, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_build_flowset(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_es = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  if (ei_truthy(f_is_straight((const Value[]){v_body, ei_int(0)}))) {
  return f_build_flowset((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_flowset((const Value[]){v_fname, v_ps, f_flow_params((const Value[]){v_ps, v_body, ei_int(0), ei_list(0, 0), v_es}), ei_int(0), v_acc}), v_es});
  } else {
  return f_build_flowset((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_flowset((const Value[]){v_fname, v_ps, v_ps, ei_int(0), v_acc}), v_es});
  }
  }
  else {
  return f_build_flowset((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_pos_leaks(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_p = argv[2];
  Value v_tnt = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(ei_ge(v_p, ei_len(v_ar)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(ei_bool(ei_truthy(f_includes((const Value[]){v_pl, ei_add(ei_add(v_nm, ei_str("#")), v_p)})) && ei_truthy(f_taint_of((const Value[]){ei_index(v_ar, v_p), v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))))) {
  return ei_bool(1);
  } else {
  return f_pos_leaks((const Value[]){v_nm, v_ar, ei_add(v_p, ei_int(1)), v_tnt, v_pl, v_es});
  }
  }
  return ei_unit();
}
Value f_call_leaks(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(f_includes((const Value[]){v_sinks, v_nm}))) {
  if (ei_truthy(f_taint_any((const Value[]){v_ar, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es, ei_int(0)}))) {
  return ei_bool(1);
  } else {
  return f_args_leak((const Value[]){v_ar, ei_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  } else {
  if (ei_truthy(f_pos_leaks((const Value[]){v_nm, v_ar, ei_int(0), v_tnt, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_args_leak((const Value[]){v_ar, ei_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  return ei_unit();
}
Value f_args_leak(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_p = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(ei_ge(v_p, ei_len(v_ar)))) {
  return ei_bool(0);
  } else {
  return ei_bool(ei_truthy(f_expr_leaks((const Value[]){ei_index(v_ar, v_p), v_tnt, v_sinks, v_pl, v_es})) || ei_truthy(f_args_leak((const Value[]){v_ar, ei_add(v_p, ei_int(1)), v_tnt, v_sinks, v_pl, v_es})));
  }
  return ei_unit();
}
Value f_expr_leaks(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_sinks = argv[2];
  Value v_pl = argv[3];
  Value v_es = argv[4];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_call_leaks((const Value[]){v_nm, v_ar, v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_bool(ei_truthy(f_expr_leaks((const Value[]){v_l, v_tnt, v_sinks, v_pl, v_es})) || ei_truthy(f_expr_leaks((const Value[]){v_r, v_tnt, v_sinks, v_pl, v_es})));
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_expr_leaks((const Value[]){v_inner, v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_args_leak((const Value[]){v_fvals, ei_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_args_leak((const Value[]){v_elems, ei_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_bool(ei_truthy(f_args_leak((const Value[]){v_kexprs, ei_int(0), v_tnt, v_sinks, v_pl, v_es})) || ei_truthy(f_args_leak((const Value[]){v_vexprs, ei_int(0), v_tnt, v_sinks, v_pl, v_es})));
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_bool(ei_truthy(f_expr_leaks((const Value[]){v_cont, v_tnt, v_sinks, v_pl, v_es})) || ei_truthy(f_expr_leaks((const Value[]){v_idx, v_tnt, v_sinks, v_pl, v_es})));
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_expr_leaks((const Value[]){v_rec, v_tnt, v_sinks, v_pl, v_es});
  }
  else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_leak_bind(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_e = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))) {
  return ei_append(f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)}), v_nm);
  } else {
  return f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)});
  }
  return ei_unit();
}
Value f_arms_leak(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_bool(0);
  } else {
  return ei_bool(ei_truthy(f_leak_body((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_tnt, v_sinks, v_pl, v_es})) || ei_truthy(f_arms_leak((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es})));
  }
  return ei_unit();
}
Value f_leak_body(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_bool(0);
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  if (ei_truthy(f_expr_leaks((const Value[]){v_e, v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_leak_bind((const Value[]){v_nm, v_e, v_tnt, v_es}), v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  if (ei_truthy(f_expr_leaks((const Value[]){v_e, v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_leak_bind((const Value[]){v_nm, v_e, v_tnt, v_es}), v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  if (ei_truthy(f_call_leaks((const Value[]){v_nm, v_ar, v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  if (ei_truthy(f_expr_leaks((const Value[]){v_e, v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  if (ei_truthy(ei_bool(ei_truthy(f_leak_body((const Value[]){v_tb, ei_int(0), v_tnt, v_sinks, v_pl, v_es})) || ei_truthy(f_leak_body((const Value[]){v_eb, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  if (ei_truthy(f_leak_body((const Value[]){v_wb, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  if (ei_truthy(f_leak_body((const Value[]){v_bd, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  if (ei_truthy(f_leak_body((const Value[]){v_bd, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  if (ei_truthy(f_leak_body((const Value[]){v_bd, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  if (ei_truthy(f_leak_body((const Value[]){v_bd, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  if (ei_truthy(f_arms_leak((const Value[]){v_arms, ei_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return ei_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else {
  return f_leak_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_leak_params(const Value *argv) {
  (void)argv;
  Value v_fname = argv[0];
  Value v_ps = argv[1];
  Value v_body = argv[2];
  Value v_j = argv[3];
  Value v_acc = argv[4];
  Value v_sinks = argv[5];
  Value v_pl = argv[6];
  Value v_es = argv[7];
  if (ei_truthy(ei_ge(v_j, ei_len(v_ps)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_leak_body((const Value[]){v_body, ei_int(0), ei_list((Value[]){ei_index(v_ps, v_j)}, 1), v_sinks, v_pl, v_es}))) {
  return f_leak_params((const Value[]){v_fname, v_ps, v_body, ei_add(v_j, ei_int(1)), ei_append(v_acc, ei_add(ei_add(v_fname, ei_str("#")), v_j)), v_sinks, v_pl, v_es});
  } else {
  return f_leak_params((const Value[]){v_fname, v_ps, v_body, ei_add(v_j, ei_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  return ei_unit();
}
Value f_build_leakset(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return f_build_leakset((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_leak_params((const Value[]){v_fname, v_ps, v_body, ei_int(0), v_acc, v_sinks, v_pl, v_es}), v_sinks, v_pl, v_es});
  }
  else {
  return f_build_leakset((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_build_leakset_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_prev = argv[1];
  Value v_sinks = argv[2];
  Value v_es = argv[3];
  Value v_next = f_build_leakset((const Value[]){v_ss, ei_int(0), ei_list(0, 0), v_sinks, v_prev, v_es});
  if (ei_truthy(ei_eq(ei_len(v_next), ei_len(v_prev)))) {
  return v_next;
  } else {
  return f_build_leakset_fix((const Value[]){v_ss, v_next, v_sinks, v_es});
  }
  return ei_unit();
}
Value f_build_aleak(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  if (ei_truthy(f_leak_body((const Value[]){v_body, ei_int(0), ei_list(0, 0), v_sinks, v_pl, v_es}))) {
  return f_build_aleak((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_fname), v_sinks, v_pl, v_es});
  } else {
  return f_build_aleak((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  else {
  return f_build_aleak((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_leak_pos_bad(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_p = argv[2];
  Value v_tnt = argv[3];
  Value v_ft = argv[4];
  Value v_rt = argv[5];
  Value v_smap = argv[6];
  if (ei_truthy(ei_ge(v_p, ei_len(v_ar)))) {
  return ei_int(0);
  } else {
  if (ei_truthy(ei_bool(ei_truthy(f_includes((const Value[]){ei_field(v_smap, "leakset"), ei_add(ei_add(v_nm, ei_str("#")), v_p)})) && ei_truthy(f_taint_of((const Value[]){ei_index(v_ar, v_p), v_tnt, v_ft, v_rt, v_smap}))))) {
  return ei_add(ei_int(1), f_leak_pos_bad((const Value[]){v_nm, v_ar, ei_add(v_p, ei_int(1)), v_tnt, v_ft, v_rt, v_smap}));
  } else {
  return f_leak_pos_bad((const Value[]){v_nm, v_ar, ei_add(v_p, ei_int(1)), v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return ei_unit();
}
Value f_leak_bad(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_ft = argv[2];
  Value v_rt = argv[3];
  Value v_ctx = argv[4];
  Value v_env = argv[5];
  Value v_att = argv[6];
  Value v_avail = argv[7];
  Value v_seen = argv[8];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  Value v_base = ei_add(ei_add(ei_add(f_leak_pos_bad((const Value[]){v_nm, v_ar, ei_int(0), v_tnt, v_ft, v_rt, ei_field(v_env, "smap")}), f_b2i((const Value[]){f_includes((const Value[]){ei_field(ei_field(v_env, "smap"), "aleak"), v_nm})})), f_b2i((const Value[]){f_includes((const Value[]){ei_field(ei_field(v_env, "smap"), "fvars"), v_nm})})), f_leak_bad_list((const Value[]){v_ar, ei_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  if (ei_truthy(f_includes((const Value[]){ei_field(ei_field(v_env, "smap"), "names"), v_nm}))) {
  return ei_add(v_base, f_fnbody_bad((const Value[]){v_nm, v_ar, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  } else {
  return v_base;
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_add(f_leak_bad((const Value[]){v_l, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad((const Value[]){v_r, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_leak_bad((const Value[]){v_inner, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_leak_bad_list((const Value[]){v_fvals, ei_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_leak_bad_list((const Value[]){v_elems, ei_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_add(f_leak_bad_list((const Value[]){v_kexprs, ei_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad_list((const Value[]){v_vexprs, ei_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_add(f_leak_bad((const Value[]){v_cont, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad((const Value[]){v_idx, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_leak_bad((const Value[]){v_rec, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else {
  return ei_int(0);
  }
  }
  return ei_unit();
}
Value f_leak_bad_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_ft = argv[3];
  Value v_rt = argv[4];
  Value v_ctx = argv[5];
  Value v_env = argv[6];
  Value v_att = argv[7];
  Value v_avail = argv[8];
  Value v_seen = argv[9];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_int(0);
  } else {
  return ei_add(f_leak_bad((const Value[]){ei_index(v_xs, v_i), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad_list((const Value[]){v_xs, ei_add(v_i, ei_int(1)), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  return ei_unit();
}
Value f_arms_ret_tainted(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_bool(0);
  } else {
  return ei_bool(ei_truthy(f_body_ret_tainted((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_tnt, v_es})) || ei_truthy(f_arms_ret_tainted((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_tnt, v_es})));
  }
  return ei_unit();
}
Value f_body_ret_tainted(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_bool(0);
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)});
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))) {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_cl, v_nm), v_es});
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)});
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, ei_list(0, 0), ei_list(0, 0), v_es}))) {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_cl, v_nm), v_es});
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cl, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  if (ei_truthy(ei_bool(ei_truthy(f_body_ret_tainted((const Value[]){v_tb, ei_int(0), v_tnt, v_es})) || ei_truthy(f_body_ret_tainted((const Value[]){v_eb, ei_int(0), v_tnt, v_es}))))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  if (ei_truthy(f_body_ret_tainted((const Value[]){v_wb, ei_int(0), v_tnt, v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  if (ei_truthy(f_arms_ret_tainted((const Value[]){v_arms, ei_int(0), v_tnt, v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  if (ei_truthy(f_body_ret_tainted((const Value[]){v_bd, ei_int(0), v_tnt, v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  if (ei_truthy(f_body_ret_tainted((const Value[]){v_bd, ei_int(0), v_tnt, v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  if (ei_truthy(f_body_ret_tainted((const Value[]){v_bd, ei_int(0), v_tnt, v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  if (ei_truthy(f_body_ret_tainted((const Value[]){v_bd, ei_int(0), v_tnt, v_es}))) {
  return ei_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  else {
  return f_body_ret_tainted((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_tnt, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_build_aret(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_es = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  if (ei_truthy(f_body_ret_tainted((const Value[]){v_body, ei_int(0), ei_list(0, 0), v_es}))) {
  return f_build_aret((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_fname), v_es});
  } else {
  return f_build_aret((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_es});
  }
  }
  else {
  return f_build_aret((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_es});
  }
  }
  }
  return ei_unit();
}
Value f_build_aret_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_prev = argv[1];
  Value v_inputs = argv[2];
  Value v_fvars = argv[3];
  Value v_es = ei_rec((const char*[]){"names", "flowset", "inputs", "aret", "fvars"}, (Value[]){ei_list(0, 0), ei_list(0, 0), v_inputs, v_prev, v_fvars}, 5);
  Value v_next = f_build_aret((const Value[]){v_ss, ei_int(0), ei_list(0, 0), v_es});
  if (ei_truthy(ei_eq(ei_len(v_next), ei_len(v_prev)))) {
  return v_next;
  } else {
  return f_build_aret_fix((const Value[]){v_ss, v_next, v_inputs, v_fvars});
  }
  return ei_unit();
}
Value f_is_fnval(const Value *argv) {
  (void)argv;
  Value v_v = argv[0];
  Value v_names = argv[1];
  Value v_cur = argv[2];
  return ei_bool(ei_truthy(f_includes((const Value[]){v_names, v_v})) || ei_truthy(f_includes((const Value[]){v_cur, v_v})));
  return ei_unit();
}
Value f_add_uniq(const Value *argv) {
  (void)argv;
  Value v_set = argv[0];
  Value v_x = argv[1];
  if (ei_truthy(f_includes((const Value[]){v_set, v_x}))) {
  return v_set;
  } else {
  return ei_append(v_set, v_x);
  }
  return ei_unit();
}
Value f_arg_fnval(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_names = argv[1];
  Value v_cur = argv[2];
  Value v_v = f_var_name((const Value[]){v_e});
  if (ei_truthy(ei_eq(v_v, ei_str("")))) {
  return ei_bool(0);
  } else {
  return f_is_fnval((const Value[]){v_v, v_names, v_cur});
  }
  return ei_unit();
}
Value f_prop_params(const Value *argv) {
  (void)argv;
  Value v_ps = argv[0];
  Value v_args = argv[1];
  Value v_i = argv[2];
  Value v_cur = argv[3];
  Value v_names = argv[4];
  if (ei_truthy(ei_bool(ei_truthy(ei_ge(v_i, ei_len(v_args))) || ei_truthy(ei_ge(v_i, ei_len(v_ps)))))) {
  return v_cur;
  } else {
  if (ei_truthy(f_arg_fnval((const Value[]){ei_index(v_args, v_i), v_names, v_cur}))) {
  return f_prop_params((const Value[]){v_ps, v_args, ei_add(v_i, ei_int(1)), f_add_uniq((const Value[]){v_cur, ei_index(v_ps, v_i)}), v_names});
  } else {
  return f_prop_params((const Value[]){v_ps, v_args, ei_add(v_i, ei_int(1)), v_cur, v_names});
  }
  }
  return ei_unit();
}
Value f_fvars_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_names = argv[1];
  Value v_cur = argv[2];
  Value v_ss = argv[3];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  if (ei_truthy(f_includes((const Value[]){v_names, v_nm}))) {
  return f_fvars_exprs((const Value[]){v_ar, ei_int(0), v_names, f_prop_params((const Value[]){f_find_fn_params((const Value[]){v_ss, v_nm, ei_int(0)}), v_ar, ei_int(0), v_cur, v_names}), v_ss});
  } else {
  return f_fvars_exprs((const Value[]){v_ar, ei_int(0), v_names, v_cur, v_ss});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return f_fvars_expr((const Value[]){v_r, v_names, f_fvars_expr((const Value[]){v_l, v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_fvars_expr((const Value[]){v_inner, v_names, v_cur, v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_fvars_exprs((const Value[]){v_fvals, ei_int(0), v_names, v_cur, v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_fvars_exprs((const Value[]){v_elems, ei_int(0), v_names, v_cur, v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = ei_payload(_m, 0);
    Value v_vx = ei_payload(_m, 1);
  return f_fvars_exprs((const Value[]){v_vx, ei_int(0), v_names, f_fvars_exprs((const Value[]){v_kx, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return f_fvars_expr((const Value[]){v_idx, v_names, f_fvars_expr((const Value[]){v_cont, v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_fvars_expr((const Value[]){v_rec, v_names, v_cur, v_ss});
  }
  else {
  return v_cur;
  }
  }
  return ei_unit();
}
Value f_fvars_exprs(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_cur = argv[3];
  Value v_ss = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return v_cur;
  } else {
  return f_fvars_exprs((const Value[]){v_ar, ei_add(v_i, ei_int(1)), v_names, f_fvars_expr((const Value[]){ei_index(v_ar, v_i), v_names, v_cur, v_ss}), v_ss});
  }
  return ei_unit();
}
Value f_fvars_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_cur = argv[3];
  Value v_ss = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_cur;
  } else {
  return f_fvars_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  return ei_unit();
}
Value f_fvars_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_cur = argv[3];
  Value v_ss = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return v_cur;
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_c1 = f_fvars_expr((const Value[]){v_e, v_names, v_cur, v_ss});
  if (ei_truthy(f_arg_fnval((const Value[]){v_e, v_names, v_c1}))) {
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_add_uniq((const Value[]){v_c1, v_nm}), v_ss});
  } else {
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, v_c1, v_ss});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_c1 = f_fvars_expr((const Value[]){v_e, v_names, v_cur, v_ss});
  if (ei_truthy(f_arg_fnval((const Value[]){v_e, v_names, v_c1}))) {
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_add_uniq((const Value[]){v_c1, v_nm}), v_ss});
  } else {
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, v_c1, v_ss});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_expr((const Value[]){ei_enumv("Call", (Value[]){v_nm, v_ar}, 2), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_expr((const Value[]){v_e, v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_eb, ei_int(0), v_names, f_fvars_stmts((const Value[]){v_tb, ei_int(0), v_names, v_cur, v_ss}), v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_wb, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_arms((const Value[]){v_arms, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_fbody = ei_payload(_m, 2);
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, f_fvars_stmts((const Value[]){v_fbody, ei_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else {
  return f_fvars_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_names, v_cur, v_ss});
  }
  }
  }
  return ei_unit();
}
Value f_build_fvars_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_names = argv[1];
  Value v_prev = argv[2];
  Value v_next = f_fvars_stmts((const Value[]){v_ss, ei_int(0), v_names, v_prev, v_ss});
  if (ei_truthy(ei_eq(ei_len(v_next), ei_len(v_prev)))) {
  return v_next;
  } else {
  return f_build_fvars_fix((const Value[]){v_ss, v_names, v_next});
  }
  return ei_unit();
}
Value f_build_smap(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_names = f_collect_fnames((const Value[]){v_ss, ei_int(0), ei_list(0, 0)});
  Value v_inputs = f_collect_inputs((const Value[]){v_ss, ei_int(0), ei_list(0, 0)});
  Value v_fvars = f_build_fvars_fix((const Value[]){v_ss, v_names, ei_list(0, 0)});
  Value v_aret = f_build_aret_fix((const Value[]){v_ss, ei_list(0, 0), v_inputs, v_fvars});
  Value v_es = ei_rec((const char*[]){"names", "flowset", "inputs", "aret", "fvars"}, (Value[]){ei_list(0, 0), ei_list(0, 0), v_inputs, v_aret, v_fvars}, 5);
  Value v_sinks = f_collect_sinks((const Value[]){v_ss, ei_int(0), ei_list(0, 0)});
  Value v_pl = f_build_leakset_fix((const Value[]){v_ss, ei_list(0, 0), v_sinks, v_es});
  return ei_rec((const char*[]){"names", "flowset", "leakset", "aleak", "inputs", "aret", "fvars"}, (Value[]){v_names, f_build_flowset((const Value[]){v_ss, ei_int(0), ei_list(0, 0), v_es}), v_pl, f_build_aleak((const Value[]){v_ss, ei_int(0), ei_list(0, 0), v_sinks, v_pl, v_es}), v_inputs, v_aret, v_fvars}, 7);
  return ei_unit();
}
Value f_is_container_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tntc = argv[1];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return ei_bool(1);
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return ei_bool(1);
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_bool(1);
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return f_includes((const Value[]){v_tntc, v_nm});
  }
  else if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e2 = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_bool(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_add_fields(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_fnames = argv[1];
  Value v_fvals = argv[2];
  Value v_i = argv[3];
  Value v_acc = argv[4];
  Value v_tnt = argv[5];
  Value v_ft = argv[6];
  Value v_rt = argv[7];
  Value v_smap = argv[8];
  if (ei_truthy(ei_ge(v_i, ei_len(v_fnames)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_taint_of((const Value[]){ei_index(v_fvals, v_i), v_tnt, v_ft, v_rt, v_smap}))) {
  return f_add_fields((const Value[]){v_nm, v_fnames, v_fvals, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_add(ei_add(v_nm, ei_str("#")), ei_index(v_fnames, v_i))), v_tnt, v_ft, v_rt, v_smap});
  } else {
  return f_add_fields((const Value[]){v_nm, v_fnames, v_fvals, ei_add(v_i, ei_int(1)), v_acc, v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return ei_unit();
}
Value f_copy_fields(const Value *argv) {
  (void)argv;
  Value v_ft = argv[0];
  Value v_oldp = argv[1];
  Value v_newp = argv[2];
  Value v_i = argv[3];
  Value v_acc = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ft)))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_starts_with(ei_index(v_ft, v_i), v_oldp))) {
  Value v_suffix = ei_substring(ei_index(v_ft, v_i), ei_len(v_oldp), ei_len(ei_index(v_ft, v_i)));
  return f_copy_fields((const Value[]){v_ft, v_oldp, v_newp, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_add(v_newp, v_suffix))});
  } else {
  return f_copy_fields((const Value[]){v_ft, v_oldp, v_newp, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_bind(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_e = argv[1];
  Value v_tnt = argv[2];
  Value v_tntc = argv[3];
  Value v_ft = argv[4];
  Value v_rt = argv[5];
  Value v_smap = argv[6];
  Value v_cleared = f_without((const Value[]){v_tnt, v_nm, ei_int(0), ei_list(0, 0)});
  Value v_clearedc = f_without((const Value[]){v_tntc, v_nm, ei_int(0), ei_list(0, 0)});
  Value v_ft1 = f_without_prefix((const Value[]){v_ft, ei_add(v_nm, ei_str("#")), ei_int(0), ei_list(0, 0)});
  Value v_rt1 = f_without((const Value[]){v_rt, v_nm, ei_int(0), ei_list(0, 0)});
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  Value v_ft2 = f_add_fields((const Value[]){v_nm, v_fnames, v_fvals, ei_int(0), v_ft1, v_tnt, v_ft, v_rt, v_smap});
  if (ei_truthy(f_taint_any((const Value[]){v_fvals, v_tnt, v_ft, v_rt, v_smap, ei_int(0)}))) {
  return ei_enumv("St", (Value[]){ei_append(v_cleared, v_nm), ei_append(v_clearedc, v_nm), v_ft2, ei_append(v_rt1, v_nm), ei_int(0)}, 5);
  } else {
  return ei_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft2, ei_append(v_rt1, v_nm), ei_int(0)}, 5);
  }
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_m = ei_payload(_m, 0);
  if (ei_truthy(f_includes((const Value[]){v_rt, v_m}))) {
  Value v_ft2 = f_copy_fields((const Value[]){v_ft, ei_add(v_m, ei_str("#")), ei_add(v_nm, ei_str("#")), ei_int(0), v_ft1});
  if (ei_truthy(f_includes((const Value[]){v_tnt, v_m}))) {
  return ei_enumv("St", (Value[]){ei_append(v_cleared, v_nm), ei_append(v_clearedc, v_nm), v_ft2, ei_append(v_rt1, v_nm), ei_int(0)}, 5);
  } else {
  return ei_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft2, ei_append(v_rt1, v_nm), ei_int(0)}, 5);
  }
  } else {
  if (ei_truthy(f_includes((const Value[]){v_tnt, v_m}))) {
  if (ei_truthy(f_includes((const Value[]){v_tntc, v_m}))) {
  return ei_enumv("St", (Value[]){ei_append(v_cleared, v_nm), ei_append(v_clearedc, v_nm), v_ft1, v_rt1, ei_int(0)}, 5);
  } else {
  return ei_enumv("St", (Value[]){ei_append(v_cleared, v_nm), v_clearedc, v_ft1, v_rt1, ei_int(0)}, 5);
  }
  } else {
  return ei_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft1, v_rt1, ei_int(0)}, 5);
  }
  }
  }
  else {
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tnt, v_ft, v_rt, v_smap}))) {
  if (ei_truthy(f_is_container_expr((const Value[]){v_e, v_tntc}))) {
  return ei_enumv("St", (Value[]){ei_append(v_cleared, v_nm), ei_append(v_clearedc, v_nm), v_ft1, v_rt1, ei_int(0)}, 5);
  } else {
  return ei_enumv("St", (Value[]){ei_append(v_cleared, v_nm), v_clearedc, v_ft1, v_rt1, ei_int(0)}, 5);
  }
  } else {
  return ei_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft1, v_rt1, ei_int(0)}, 5);
  }
  }
  }
  return ei_unit();
}
Value f_expr_bad(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_tntc = argv[2];
  Value v_ctx = argv[3];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return f_b2i((const Value[]){f_is_priv_class((const Value[]){v_ctx})});
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_add(f_b2i((const Value[]){ei_ne(v_ctx, ei_str("quar"))}), f_expr_bad((const Value[]){v_inner, v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(f_is_priv_class((const Value[]){v_ctx})) && ei_truthy(f_includes((const Value[]){v_tnt, v_nm})))) && ei_truthy(ei_eq(f_includes((const Value[]){v_tntc, v_nm}), ei_bool(0)))))) {
  return ei_int(1);
  } else {
  return ei_int(0);
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_add(f_expr_bad((const Value[]){v_l, v_tnt, v_tntc, v_ctx}), f_expr_bad((const Value[]){v_r, v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_expr_bad_list((const Value[]){v_ar, ei_int(0), v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_expr_bad_list((const Value[]){v_fvals, ei_int(0), v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_expr_bad_list((const Value[]){v_elems, ei_int(0), v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_add(f_expr_bad_list((const Value[]){v_kexprs, ei_int(0), v_tnt, v_tntc, v_ctx}), f_expr_bad_list((const Value[]){v_vexprs, ei_int(0), v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_add(f_expr_bad((const Value[]){v_cont, v_tnt, v_tntc, v_ctx}), f_expr_bad((const Value[]){v_idx, v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_expr_bad((const Value[]){v_rec, v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e2 = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_x = ei_payload(_m, 1);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_int(0);
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_int(0);
  }
  }
  return ei_unit();
}
Value f_expr_bad_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_tntc = argv[3];
  Value v_ctx = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_int(0);
  } else {
  return ei_add(f_expr_bad((const Value[]){ei_index(v_xs, v_i), v_tnt, v_tntc, v_ctx}), f_expr_bad_list((const Value[]){v_xs, ei_add(v_i, ei_int(1)), v_tnt, v_tntc, v_ctx}));
  }
  return ei_unit();
}
Value f_check_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_st = argv[2];
  Value v_ctx = argv[3];
  Value v_env = argv[4];
  Value v_att = argv[5];
  Value v_avail = argv[6];
  Value v_seen = argv[7];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_st;
  } else {
  { Value _m = f_check_stmt((const Value[]){ei_index(v_ss, v_i), v_st, v_ctx, v_env, v_att, v_avail, v_seen});
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_c = ei_payload(_m, 1);
    Value v_f = ei_payload(_m, 2);
    Value v_r = ei_payload(_m, 3);
    Value v_b = ei_payload(_m, 4);
    Value v_l = ei_payload(_m, 5);
  return f_check_stmts((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_enumv("St", (Value[]){v_t, v_c, v_f, v_r, v_b, v_l}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  }
  }
  return ei_unit();
}
Value f_check_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_st = argv[2];
  Value v_ctx = argv[3];
  Value v_env = argv[4];
  Value v_att = argv[5];
  Value v_avail = argv[6];
  Value v_seen = argv[7];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_st;
  } else {
  { Value _m = f_check_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_st, v_ctx, v_env, v_att, v_avail, v_seen});
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_c = ei_payload(_m, 1);
    Value v_f = ei_payload(_m, 2);
    Value v_r = ei_payload(_m, 3);
    Value v_b = ei_payload(_m, 4);
    Value v_l = ei_payload(_m, 5);
  return f_check_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), ei_enumv("St", (Value[]){v_t, v_c, v_f, v_r, v_b, v_l}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  }
  }
  return ei_unit();
}
Value f_find_fn_params(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_list(0, 0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_fname, v_nm))) {
  return v_ps;
  } else {
  return f_find_fn_params((const Value[]){v_ss, v_nm, ei_add(v_i, ei_int(1))});
  }
  }
  else {
  return f_find_fn_params((const Value[]){v_ss, v_nm, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_find_fn_body(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_list(0, 0);
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_fname, v_nm))) {
  return v_body;
  } else {
  return f_find_fn_body((const Value[]){v_ss, v_nm, ei_add(v_i, ei_int(1))});
  }
  }
  else {
  return f_find_fn_body((const Value[]){v_ss, v_nm, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_bind_params(const Value *argv) {
  (void)argv;
  Value v_ps = argv[0];
  Value v_ar = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  Value v_tnt = argv[4];
  Value v_ft = argv[5];
  Value v_rt = argv[6];
  Value v_smap = argv[7];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ps)))) {
  return v_acc;
  } else {
  if (ei_truthy(ei_lt(v_i, ei_len(v_ar)))) {
  if (ei_truthy(f_taint_of((const Value[]){ei_index(v_ar, v_i), v_tnt, v_ft, v_rt, v_smap}))) {
  return f_bind_params((const Value[]){v_ps, v_ar, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_ps, v_i)), v_tnt, v_ft, v_rt, v_smap});
  } else {
  return f_bind_params((const Value[]){v_ps, v_ar, ei_add(v_i, ei_int(1)), v_acc, v_tnt, v_ft, v_rt, v_smap});
  }
  } else {
  return f_bind_params((const Value[]){v_ps, v_ar, ei_add(v_i, ei_int(1)), v_acc, v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return ei_unit();
}
Value f_tainted_globals(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_tg = argv[2];
  Value v_smap = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_tg;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  if (ei_truthy(f_taint_of((const Value[]){v_e, v_tg, ei_list(0, 0), ei_list(0, 0), v_smap}))) {
  return f_tainted_globals((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_tg, v_nm), v_smap});
  } else {
  return f_tainted_globals((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_tg, v_smap});
  }
  }
  else {
  return f_tainted_globals((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_tg, v_smap});
  }
  }
  }
  return ei_unit();
}
Value f_set_minus(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_ys = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_includes((const Value[]){v_ys, ei_index(v_xs, v_i)}))) {
  return f_set_minus((const Value[]){v_xs, v_ys, ei_add(v_i, ei_int(1)), v_acc});
  } else {
  return f_set_minus((const Value[]){v_xs, v_ys, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_index(v_xs, v_i))});
  }
  }
  return ei_unit();
}
Value f_fnbody_bad(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_tnt = argv[2];
  Value v_ft = argv[3];
  Value v_rt = argv[4];
  Value v_ctx = argv[5];
  Value v_env = argv[6];
  Value v_att = argv[7];
  Value v_avail = argv[8];
  Value v_seen = argv[9];
  if (ei_truthy(f_includes((const Value[]){v_seen, v_nm}))) {
  return ei_int(0);
  } else {
  Value v_bd = f_find_fn_body((const Value[]){ei_field(v_env, "ss"), v_nm, ei_int(0)});
  Value v_params = f_find_fn_params((const Value[]){ei_field(v_env, "ss"), v_nm, ei_int(0)});
  Value v_btnt = ei_concat(f_bind_params((const Value[]){v_params, v_ar, ei_int(0), ei_list(0, 0), v_tnt, v_ft, v_rt, ei_field(v_env, "smap")}), f_set_minus((const Value[]){ei_field(v_env, "tglobals"), v_params, ei_int(0), ei_list(0, 0)}));
  { Value _m = f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_btnt, ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6), v_ctx, v_env, v_att, v_avail, ei_append(v_seen, v_nm)});
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_c = ei_payload(_m, 1);
    Value v_f = ei_payload(_m, 2);
    Value v_r = ei_payload(_m, 3);
    Value v_b = ei_payload(_m, 4);
    Value v_l = ei_payload(_m, 5);
  return v_b;
  }
  }
  }
  return ei_unit();
}
Value f_first_bl(const Value *argv) {
  (void)argv;
  Value v_bl = argv[0];
  Value v_viol = argv[1];
  Value v_ln = argv[2];
  if (ei_truthy(ei_ne(v_bl, ei_int(0)))) {
  return v_bl;
  } else {
  if (ei_truthy(ei_gt(v_viol, ei_int(0)))) {
  return v_ln;
  } else {
  return ei_int(0);
  }
  }
  return ei_unit();
}
Value f_check_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_st = argv[1];
  Value v_ctx = argv[2];
  Value v_env = argv[3];
  Value v_att = argv[4];
  Value v_avail = argv[5];
  Value v_seen = argv[6];
  { Value _m = v_st;
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_tnt = ei_payload(_m, 0);
    Value v_tntc = ei_payload(_m, 1);
    Value v_ft = ei_payload(_m, 2);
    Value v_rt = ei_payload(_m, 3);
    Value v_bad = ei_payload(_m, 4);
    Value v_bl = ei_payload(_m, 5);
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_b2 = ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_e, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_e, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  { Value _m = f_bind((const Value[]){v_nm, v_e, v_tnt, v_tntc, v_ft, v_rt, ei_field(v_env, "smap")});
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t2 = ei_payload(_m, 0);
    Value v_c2 = ei_payload(_m, 1);
    Value v_f2 = ei_payload(_m, 2);
    Value v_r2 = ei_payload(_m, 3);
    Value v_z = ei_payload(_m, 4);
  return ei_enumv("St", (Value[]){v_t2, v_c2, v_f2, v_r2, v_b2, v_bl}, 6);
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  Value v_b2 = ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_e, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_e, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  { Value _m = f_bind((const Value[]){v_nm, v_e, v_tnt, v_tntc, v_ft, v_rt, ei_field(v_env, "smap")});
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t2 = ei_payload(_m, 0);
    Value v_c2 = ei_payload(_m, 1);
    Value v_f2 = ei_payload(_m, 2);
    Value v_r2 = ei_payload(_m, 3);
    Value v_z = ei_payload(_m, 4);
  return ei_enumv("St", (Value[]){v_t2, v_c2, v_f2, v_r2, v_b2, v_bl}, 6);
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6), ei_str("quar"), v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  Value v_opened = ei_add(v_bad, f_b2i((const Value[]){ei_eq(v_ctx, ei_str("quar"))}));
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), ei_str("priv"), v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  Value v_opened = ei_add(v_bad, f_b2i((const Value[]){ei_eq(v_ctx, ei_str("quar"))}));
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), ei_str("commit"), v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  Value v_opened = ei_add(ei_add(v_bad, f_b2i((const Value[]){ei_eq(v_ctx, ei_str("quar"))})), f_caps_bad((const Value[]){v_caps, ei_int(0), v_env}));
  Value v_inner = ei_str("priv");
  if (ei_truthy(ei_eq(v_ctx, ei_str("commit")))) {
  if (ei_truthy(v_att)) {
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), ei_str("commit"), v_env, ei_bool(1), f_intersect((const Value[]){v_caps, v_avail, ei_int(0), ei_list(0, 0)}), v_seen});
  } else {
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), ei_str("commit"), v_env, ei_bool(1), v_caps, v_seen});
  }
  } else {
  if (ei_truthy(v_att)) {
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), v_inner, v_env, ei_bool(1), f_intersect((const Value[]){v_caps, v_avail, ei_int(0), ei_list(0, 0)}), v_seen});
  } else {
  return f_check_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), v_inner, v_env, ei_bool(1), v_caps, v_seen});
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_argctx = f_expr_bad_list((const Value[]){v_ar, ei_int(0), v_tnt, v_tntc, v_ctx});
  if (ei_truthy(f_is_sink((const Value[]){v_nm, v_env}))) {
  Value v_notpriv = f_b2i((const Value[]){ei_eq(f_is_priv_class((const Value[]){v_ctx}), ei_bool(0))});
  Value v_tainted = f_b2i((const Value[]){f_taint_any((const Value[]){v_ar, v_tnt, v_ft, v_rt, ei_field(v_env, "smap"), ei_int(0)})});
  Value v_notcommit = f_b2i((const Value[]){ei_bool(ei_truthy(f_is_irrev((const Value[]){v_nm, v_env})) && ei_truthy(ei_ne(v_ctx, ei_str("commit"))))});
  Value v_kbad = f_kind_bad((const Value[]){v_nm, v_env});
  Value v_attbad = f_b2i((const Value[]){ei_bool(ei_truthy(v_att) && ei_truthy(ei_eq(f_includes((const Value[]){v_avail, v_nm}), ei_bool(0))))});
  Value v_viol = ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(v_argctx, v_notpriv), v_tainted), v_notcommit), v_kbad), v_attbad), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(v_bad, v_viol), f_first_bl((const Value[]){v_bl, v_viol, v_ln})}, 6);
  } else {
  Value v_viol = ei_add(v_argctx, f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(v_bad, v_viol), f_first_bl((const Value[]){v_bl, v_viol, v_ln})}, 6);
  }
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  Value v_cbad = ei_add(ei_add(f_expr_bad((const Value[]){v_c, v_tnt, v_tntc, v_ctx}), f_b2i((const Value[]){f_taint_of((const Value[]){v_c, v_tnt, v_ft, v_rt, ei_field(v_env, "smap")})})), f_leak_bad((const Value[]){v_c, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  { Value _m = f_check_stmts((const Value[]){v_tb, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(v_bad, v_cbad), v_bl}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t2 = ei_payload(_m, 0);
    Value v_c2 = ei_payload(_m, 1);
    Value v_f2 = ei_payload(_m, 2);
    Value v_r2 = ei_payload(_m, 3);
    Value v_b2 = ei_payload(_m, 4);
    Value v_l2 = ei_payload(_m, 5);
  return f_check_stmts((const Value[]){v_eb, ei_int(0), ei_enumv("St", (Value[]){v_t2, v_c2, v_f2, v_r2, v_b2, v_l2}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  Value v_cbad = ei_add(ei_add(f_expr_bad((const Value[]){v_c, v_tnt, v_tntc, v_ctx}), f_b2i((const Value[]){f_taint_of((const Value[]){v_c, v_tnt, v_ft, v_rt, ei_field(v_env, "smap")})})), f_leak_bad((const Value[]){v_c, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return f_check_stmts((const Value[]){v_wb, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(v_bad, v_cbad), v_bl}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_sbad = ei_add(ei_add(f_expr_bad((const Value[]){v_scrut, v_tnt, v_tntc, v_ctx}), f_b2i((const Value[]){f_taint_of((const Value[]){v_scrut, v_tnt, v_ft, v_rt, ei_field(v_env, "smap")})})), f_leak_bad((const Value[]){v_scrut, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return f_check_arms((const Value[]){v_arms, ei_int(0), ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(v_bad, v_sbad), f_first_bl((const Value[]){v_bl, v_sbad, v_ln})}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_e, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_e, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, ei_add(ei_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  }
  }
  }
  return ei_unit();
}
Value f_check_program(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  Value v_sm = f_build_smap((const Value[]){v_ss});
  Value v_env = ei_rec((const char*[]){"sinks", "irrev", "kinds", "allowed", "haspolicy", "smap", "ss", "tglobals"}, (Value[]){f_collect_sinks((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_irrev((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_kinds((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_find_allow((const Value[]){v_ss, ei_int(0)}), f_has_allow((const Value[]){v_ss, ei_int(0)}), v_sm, v_ss, f_tainted_globals((const Value[]){v_ss, ei_int(0), ei_list(0, 0), v_sm})}, 8);
  return f_check_stmts((const Value[]){v_ss, ei_int(0), ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6), ei_str("top"), v_env, ei_bool(0), ei_list(0, 0), ei_list(0, 0)});
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Fetch") == 0) {
    Value v_src = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Import") == 0) {
    Value v_mname = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  else if (strcmp(ei_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = ei_payload(_m, 0);
  return ei_enumv("St", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_list(0, 0), ei_int(0), ei_int(0)}, 6);
  }
  }
  return ei_unit();
}
Value f_cost_inf(const Value *argv) {
  (void)argv;
  return ei_int(1000000000);
  return ei_unit();
}
Value f_imax(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  if (ei_truthy(ei_gt(v_a, v_b))) {
  return v_a;
  } else {
  return v_b;
  }
  return ei_unit();
}
Value f_dig_val(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_index_of(ei_str("0123456789"), v_c);
  return ei_unit();
}
Value f_parse_int(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return f_parse_int_loop((const Value[]){v_s, ei_int(0), ei_int(0)});
  return ei_unit();
}
Value f_parse_int_loop(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_s)))) {
  return v_acc;
  } else {
  return f_parse_int_loop((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(ei_mul(v_acc, ei_int(10)), f_dig_val((const Value[]){ei_substring(v_s, v_i, ei_add(v_i, ei_int(1)))}))});
  }
  return ei_unit();
}
Value f_mods_cost(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_mods)))) {
  return ei_int(1);
  } else {
  if (ei_truthy(ei_eq(ei_index(v_mods, v_i), ei_str("cost")))) {
  return f_parse_int((const Value[]){ei_index(v_mods, ei_add(v_i, ei_int(1)))});
  } else {
  return f_mods_cost((const Value[]){v_mods, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_add_costs(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_names)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_is_effect_mods((const Value[]){ei_index(v_mods, v_j)}))) {
  return f_add_costs((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), ei_append(v_acc, f_mods_cost((const Value[]){ei_index(v_mods, v_j), ei_int(0)}))});
  } else {
  return f_add_costs((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_collect_costs(const Value *argv) {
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
  return f_collect_costs((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_costs((const Value[]){v_names, v_mods, ei_int(0), v_acc})});
  }
  else {
  return f_collect_costs((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_collect_fnames(const Value *argv) {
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
  return f_collect_fnames((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_fname)});
  }
  else {
  return f_collect_fnames((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_collect_fbodies(const Value *argv) {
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
  return f_collect_fbodies((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_body)});
  }
  else {
  return f_collect_fbodies((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_find_budget(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_sub(ei_int(0), ei_int(1));
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "Budget") == 0) {
    Value v_n = ei_payload(_m, 0);
  return f_parse_int((const Value[]){v_n});
  }
  else {
  return f_find_budget((const Value[]){v_ss, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_cost_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_cx = argv[1];
  Value v_vis = argv[2];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_cost_call((const Value[]){v_nm, v_ar, v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return ei_add(f_cost_expr((const Value[]){v_l, v_cx, v_vis}), f_cost_expr((const Value[]){v_r, v_cx, v_vis}));
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_cost_expr((const Value[]){v_inner, v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_cost_expr_list((const Value[]){v_fvals, ei_int(0), v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_cost_expr_list((const Value[]){v_elems, ei_int(0), v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return ei_add(f_cost_expr_list((const Value[]){v_kexprs, ei_int(0), v_cx, v_vis}), f_cost_expr_list((const Value[]){v_vexprs, ei_int(0), v_cx, v_vis}));
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return ei_add(f_cost_expr((const Value[]){v_cont, v_cx, v_vis}), f_cost_expr((const Value[]){v_idx, v_cx, v_vis}));
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_cost_expr((const Value[]){v_rec, v_cx, v_vis});
  }
  else {
  return ei_int(0);
  }
  }
  return ei_unit();
}
Value f_cost_expr_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_int(0);
  } else {
  return ei_add(f_cost_expr((const Value[]){ei_index(v_xs, v_i), v_cx, v_vis}), f_cost_expr_list((const Value[]){v_xs, ei_add(v_i, ei_int(1)), v_cx, v_vis}));
  }
  return ei_unit();
}
Value f_cost_call(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  Value v_ac = f_cost_expr_list((const Value[]){v_ar, ei_int(0), v_cx, v_vis});
  Value v_ai = f_find_index((const Value[]){ei_field(v_vis, "names"), v_nm});
  if (ei_truthy(ei_ge(v_ai, ei_int(0)))) {
  return ei_add(v_ac, ei_index(ei_field(v_vis, "vals"), v_ai));
  } else {
  Value v_fi = f_find_index((const Value[]){ei_field(v_cx, "fnames"), v_nm});
  if (ei_truthy(ei_ge(v_fi, ei_int(0)))) {
  Value v_vis1 = ei_rec((const char*[]){"names", "vals"}, (Value[]){ei_concat(ei_list((Value[]){v_nm}, 1), ei_field(v_vis, "names")), ei_concat(ei_list((Value[]){ei_int(0)}, 1), ei_field(v_vis, "vals"))}, 2);
  Value v_b1 = f_cost_stmts((const Value[]){ei_index(ei_field(v_cx, "fbodies"), v_fi), ei_int(0), v_cx, v_vis1});
  Value v_vis2 = ei_rec((const char*[]){"names", "vals"}, (Value[]){ei_concat(ei_list((Value[]){v_nm}, 1), ei_field(v_vis, "names")), ei_concat(ei_list((Value[]){v_b1}, 1), ei_field(v_vis, "vals"))}, 2);
  Value v_b2 = f_cost_stmts((const Value[]){ei_index(ei_field(v_cx, "fbodies"), v_fi), ei_int(0), v_cx, v_vis2});
  if (ei_truthy(ei_eq(v_b1, v_b2))) {
  return ei_add(v_ac, v_b1);
  } else {
  return ei_add(v_ac, f_cost_inf(0));
  }
  } else {
  Value v_ci = f_find_index((const Value[]){ei_field(v_cx, "cnames"), v_nm});
  if (ei_truthy(ei_ge(v_ci, ei_int(0)))) {
  return ei_add(v_ac, ei_index(ei_field(v_cx, "ccosts"), v_ci));
  } else {
  return v_ac;
  }
  }
  }
  return ei_unit();
}
Value f_max_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_int(0);
  } else {
  return f_imax((const Value[]){f_cost_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_cx, v_vis}), f_max_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_cx, v_vis})});
  }
  return ei_unit();
}
Value f_cost_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cx = argv[1];
  Value v_vis = argv[2];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_cost_expr((const Value[]){v_e, v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_cost_expr((const Value[]){v_e, v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_cost_call((const Value[]){v_nm, v_ar, v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_cost_expr((const Value[]){v_e, v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_cost_stmts((const Value[]){v_bd, ei_int(0), v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_cost_stmts((const Value[]){v_bd, ei_int(0), v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_cost_stmts((const Value[]){v_bd, ei_int(0), v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_cost_stmts((const Value[]){v_bd, ei_int(0), v_cx, v_vis});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return ei_add(f_cost_expr((const Value[]){v_c, v_cx, v_vis}), f_imax((const Value[]){f_cost_stmts((const Value[]){v_tb, ei_int(0), v_cx, v_vis}), f_cost_stmts((const Value[]){v_eb, ei_int(0), v_cx, v_vis})}));
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  if (ei_truthy(ei_bool(ei_truthy(ei_gt(f_cost_expr((const Value[]){v_c, v_cx, v_vis}), ei_int(0))) || ei_truthy(ei_gt(f_cost_stmts((const Value[]){v_wb, ei_int(0), v_cx, v_vis}), ei_int(0)))))) {
  return f_cost_inf(0);
  } else {
  return ei_int(0);
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return ei_add(f_cost_expr((const Value[]){v_scrut, v_cx, v_vis}), f_max_arms((const Value[]){v_arms, ei_int(0), v_cx, v_vis}));
  }
  else {
  return f_cost_expr((const Value[]){v_nd, v_cx, v_vis});
  }
  }
  return ei_unit();
}
Value f_cost_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return ei_int(0);
  } else {
  return ei_add(f_cost_stmt((const Value[]){ei_index(v_ss, v_i), v_cx, v_vis}), f_cost_stmts((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_cx, v_vis}));
  }
  return ei_unit();
}
Value f_cost_check(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  Value v_bud = f_find_budget((const Value[]){v_ss, ei_int(0)});
  if (ei_truthy(ei_lt(v_bud, ei_int(0)))) {
  return ei_int(0);
  } else {
  Value v_cx = ei_rec((const char*[]){"fnames", "fbodies", "cnames", "ccosts"}, (Value[]){f_collect_fnames((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_fbodies((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_sinks((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_costs((const Value[]){v_ss, ei_int(0), ei_list(0, 0)})}, 4);
  if (ei_truthy(ei_gt(f_cost_stmts((const Value[]){v_ss, ei_int(0), v_cx, ei_rec((const char*[]){"names", "vals"}, (Value[]){ei_list(0, 0), ei_list(0, 0)}, 2)}), v_bud))) {
  return ei_int(1);
  } else {
  return ei_int(0);
  }
  }
  }
  else {
  return ei_int(0);
  }
  }
  return ei_unit();
}
Value f_imin(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  if (ei_truthy(ei_lt(v_a, v_b))) {
  return v_a;
  } else {
  return v_b;
  }
  return ei_unit();
}
Value f_mods_creq(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_mods)))) {
  return ei_int(0);
  } else {
  if (ei_truthy(ei_eq(ei_index(v_mods, v_i), ei_str("confidence")))) {
  return f_parse_int((const Value[]){ei_index(v_mods, ei_add(v_i, ei_int(1)))});
  } else {
  return f_mods_creq((const Value[]){v_mods, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_add_creq(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_j, ei_len(v_names)))) {
  return v_acc;
  } else {
  if (ei_truthy(f_is_effect_mods((const Value[]){ei_index(v_mods, v_j)}))) {
  return f_add_creq((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), ei_append(v_acc, f_mods_creq((const Value[]){ei_index(v_mods, v_j), ei_int(0)}))});
  } else {
  return f_add_creq((const Value[]){v_names, v_mods, ei_add(v_j, ei_int(1)), v_acc});
  }
  }
  return ei_unit();
}
Value f_collect_creq(const Value *argv) {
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
  return f_collect_creq((const Value[]){v_ss, ei_add(v_i, ei_int(1)), f_add_creq((const Value[]){v_names, v_mods, ei_int(0), v_acc})});
  }
  else {
  return f_collect_creq((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_hundreds(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  Value v_acc = argv[1];
  if (ei_truthy(ei_le(v_n, ei_int(0)))) {
  return v_acc;
  } else {
  return f_hundreds((const Value[]){ei_sub(v_n, ei_int(1)), ei_append(v_acc, ei_int(100))});
  }
  return ei_unit();
}
Value f_cret_lookup(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_rq = argv[1];
  Value v_idx = f_find_index((const Value[]){ei_field(v_rq, "fnames"), v_nm});
  if (ei_truthy(ei_ge(v_idx, ei_int(0)))) {
  if (ei_truthy(ei_lt(v_idx, ei_len(ei_field(v_rq, "cret"))))) {
  return ei_index(ei_field(v_rq, "cret"), v_idx);
  } else {
  return ei_int(100);
  }
  } else {
  return ei_int(100);
  }
  return ei_unit();
}
Value f_cret_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cn = argv[2];
  Value v_cv = argv[3];
  Value v_rq = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_int(100);
  } else {
  return f_imin((const Value[]){f_cret_body((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_cn, v_cv, v_rq}), f_cret_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  }
  return ei_unit();
}
Value f_tail_from(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_list(0, 0);
  } else {
  return ei_concat(ei_list((Value[]){ei_index(v_xs, v_i)}, 1), f_tail_from((const Value[]){v_xs, ei_add(v_i, ei_int(1))}));
  }
  return ei_unit();
}
Value f_cret_body(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_cn = argv[2];
  Value v_cv = argv[3];
  Value v_rq = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_int(100);
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_concat(ei_list((Value[]){v_nm}, 1), v_cn), ei_concat(ei_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_concat(ei_list((Value[]){v_nm}, 1), v_cn), ei_concat(ei_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_imin((const Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return f_imin((const Value[]){f_imin((const Value[]){f_cret_body((const Value[]){v_tb, ei_int(0), v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_eb, ei_int(0), v_cn, v_cv, v_rq})}), f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_imin((const Value[]){f_cret_body((const Value[]){v_wb, ei_int(0), v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_imin((const Value[]){f_cret_arms((const Value[]){v_arms, ei_int(0), v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_cret_body((const Value[]){ei_concat(v_bd, f_tail_from((const Value[]){v_body, ei_add(v_i, ei_int(1))})), ei_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_cret_body((const Value[]){ei_concat(v_bd, f_tail_from((const Value[]){v_body, ei_add(v_i, ei_int(1))})), ei_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_cret_body((const Value[]){ei_concat(v_bd, f_tail_from((const Value[]){v_body, ei_add(v_i, ei_int(1))})), ei_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_cret_body((const Value[]){ei_concat(v_bd, f_tail_from((const Value[]){v_body, ei_add(v_i, ei_int(1))})), ei_int(0), v_cn, v_cv, v_rq});
  }
  else {
  return f_cret_body((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq});
  }
  }
  }
  return ei_unit();
}
Value f_build_cret(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_rq = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_ss, v_i);
  if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_body = ei_payload(_m, 2);
  return f_build_cret((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, f_cret_body((const Value[]){v_body, ei_int(0), ei_list(0, 0), ei_list(0, 0), v_rq})), v_rq});
  }
  else {
  return f_build_cret((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc, v_rq});
  }
  }
  }
  return ei_unit();
}
Value f_cret_eq(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_a)))) {
  return ei_bool(1);
  } else {
  if (ei_truthy(ei_eq(ei_index(v_a, v_i), ei_index(v_b, v_i)))) {
  return f_cret_eq((const Value[]){v_a, v_b, ei_add(v_i, ei_int(1))});
  } else {
  return ei_bool(0);
  }
  }
  return ei_unit();
}
Value f_build_cret_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_fnames = argv[1];
  Value v_prev = argv[2];
  Value v_rq = ei_rec((const char*[]){"names", "reqs", "fnames", "flowset", "cret"}, (Value[]){ei_list(0, 0), ei_list(0, 0), v_fnames, ei_list(0, 0), v_prev}, 5);
  Value v_next = f_build_cret((const Value[]){v_ss, ei_int(0), ei_list(0, 0), v_rq});
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(ei_len(v_next), ei_len(v_prev))) && ei_truthy(f_cret_eq((const Value[]){v_next, v_prev, ei_int(0)}))))) {
  return v_next;
  } else {
  return f_build_cret_fix((const Value[]){v_ss, v_fnames, v_next});
  }
  return ei_unit();
}
Value f_conf_of(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_cn = argv[1];
  Value v_cv = argv[2];
  Value v_rq = argv[3];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_parse_int((const Value[]){v_conf});
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  Value v_idx = f_find_index((const Value[]){v_cn, v_nm});
  if (ei_truthy(ei_ge(v_idx, ei_int(0)))) {
  return ei_index(v_cv, v_idx);
  } else {
  return ei_int(100);
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  return f_imin((const Value[]){f_conf_of((const Value[]){v_l, v_cn, v_cv, v_rq}), f_conf_of((const Value[]){v_r, v_cn, v_cv, v_rq})});
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  if (ei_truthy(f_includes((const Value[]){ei_field(v_rq, "fnames"), v_nm}))) {
  return f_imin((const Value[]){f_conf_flow_min((const Value[]){v_ar, v_nm, ei_int(0), v_cn, v_cv, v_rq}), f_cret_lookup((const Value[]){v_nm, v_rq})});
  } else {
  return f_conf_min_list((const Value[]){v_ar, ei_int(0), v_cn, v_cv, v_rq});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_conf_min_list((const Value[]){v_fvals, ei_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_conf_min_list((const Value[]){v_elems, ei_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = ei_payload(_m, 0);
    Value v_vexprs = ei_payload(_m, 1);
  return f_imin((const Value[]){f_conf_min_list((const Value[]){v_kexprs, ei_int(0), v_cn, v_cv, v_rq}), f_conf_min_list((const Value[]){v_vexprs, ei_int(0), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx2 = ei_payload(_m, 1);
  return f_conf_of((const Value[]){v_cont, v_cn, v_cv, v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_conf_of((const Value[]){v_rec, v_cn, v_cv, v_rq});
  }
  else {
  return ei_int(100);
  }
  }
  return ei_unit();
}
Value f_conf_min_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_cn = argv[2];
  Value v_cv = argv[3];
  Value v_rq = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_xs)))) {
  return ei_int(100);
  } else {
  return f_imin((const Value[]){f_conf_of((const Value[]){ei_index(v_xs, v_i), v_cn, v_cv, v_rq}), f_conf_min_list((const Value[]){v_xs, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  }
  return ei_unit();
}
Value f_conf_flow_min(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_cn = argv[3];
  Value v_cv = argv[4];
  Value v_rq = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_int(100);
  } else {
  if (ei_truthy(f_includes((const Value[]){ei_field(v_rq, "flowset"), ei_add(ei_add(v_nm, ei_str("#")), v_i)}))) {
  return f_imin((const Value[]){f_conf_of((const Value[]){ei_index(v_ar, v_i), v_cn, v_cv, v_rq}), f_conf_flow_min((const Value[]){v_ar, v_nm, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq})});
  } else {
  return f_conf_flow_min((const Value[]){v_ar, v_nm, ei_add(v_i, ei_int(1)), v_cn, v_cv, v_rq});
  }
  }
  return ei_unit();
}
Value f_conf_args_bad(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_req = argv[2];
  Value v_cn = argv[3];
  Value v_cv = argv[4];
  Value v_rq = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_int(0);
  } else {
  return ei_add(f_b2i((const Value[]){ei_lt(f_conf_of((const Value[]){ei_index(v_ar, v_i), v_cn, v_cv, v_rq}), v_req)}), f_conf_args_bad((const Value[]){v_ar, ei_add(v_i, ei_int(1)), v_req, v_cn, v_cv, v_rq}));
  }
  return ei_unit();
}
Value f_req_of(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_rq = argv[1];
  Value v_ri = f_find_index((const Value[]){ei_field(v_rq, "names"), v_nm});
  if (ei_truthy(ei_ge(v_ri, ei_int(0)))) {
  return ei_index(ei_field(v_rq, "reqs"), v_ri);
  } else {
  return ei_int(0);
  }
  return ei_unit();
}
Value f_conf_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cst = argv[1];
  Value v_rq = argv[2];
  { Value _m = v_cst;
  if (strcmp(ei_enum_tag(_m), "Cst") == 0) {
    Value v_cn = ei_payload(_m, 0);
    Value v_cv = ei_payload(_m, 1);
    Value v_bad = ei_payload(_m, 2);
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_enumv("Cst", (Value[]){ei_concat(ei_list((Value[]){v_nm}, 1), v_cn), ei_concat(ei_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_bad}, 3);
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return ei_enumv("Cst", (Value[]){ei_concat(ei_list((Value[]){v_nm}, 1), v_cn), ei_concat(ei_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_bad}, 3);
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  if (ei_truthy(f_includes((const Value[]){ei_field(v_rq, "names"), v_nm}))) {
  return ei_enumv("Cst", (Value[]){v_cn, v_cv, ei_add(v_bad, f_conf_args_bad((const Value[]){v_ar, ei_int(0), f_req_of((const Value[]){v_nm, v_rq}), v_cn, v_cv, v_rq}))}, 3);
  } else {
  return ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3);
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_conf_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_conf_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_conf_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_conf_stmts((const Value[]){v_bd, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  { Value _m = f_conf_stmts((const Value[]){v_tb, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  if (strcmp(ei_enum_tag(_m), "Cst") == 0) {
    Value v_cn2 = ei_payload(_m, 0);
    Value v_cv2 = ei_payload(_m, 1);
    Value v_b2 = ei_payload(_m, 2);
  return f_conf_stmts((const Value[]){v_eb, ei_int(0), ei_enumv("Cst", (Value[]){v_cn2, v_cv2, v_b2}, 3), v_rq});
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_conf_stmts((const Value[]){v_wb, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_conf_arms((const Value[]){v_arms, ei_int(0), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else {
  return ei_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3);
  }
  }
  }
  }
  return ei_unit();
}
Value f_conf_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cst = argv[2];
  Value v_rq = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_cst;
  } else {
  { Value _m = f_conf_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_cst, v_rq});
  if (strcmp(ei_enum_tag(_m), "Cst") == 0) {
    Value v_cn = ei_payload(_m, 0);
    Value v_cv = ei_payload(_m, 1);
    Value v_b = ei_payload(_m, 2);
  return f_conf_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_b}, 3), v_rq});
  }
  }
  }
  return ei_unit();
}
Value f_conf_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_cst = argv[2];
  Value v_rq = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ss)))) {
  return v_cst;
  } else {
  { Value _m = f_conf_stmt((const Value[]){ei_index(v_ss, v_i), v_cst, v_rq});
  if (strcmp(ei_enum_tag(_m), "Cst") == 0) {
    Value v_cn = ei_payload(_m, 0);
    Value v_cv = ei_payload(_m, 1);
    Value v_b = ei_payload(_m, 2);
  return f_conf_stmts((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_enumv("Cst", (Value[]){v_cn, v_cv, v_b}, 3), v_rq});
  }
  }
  }
  return ei_unit();
}
Value f_conf_check(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  Value v_sm = f_build_smap((const Value[]){v_ss});
  Value v_cret = f_build_cret_fix((const Value[]){v_ss, ei_field(v_sm, "names"), f_hundreds((const Value[]){ei_len(ei_field(v_sm, "names")), ei_list(0, 0)})});
  Value v_rq = ei_rec((const char*[]){"names", "reqs", "fnames", "flowset", "cret"}, (Value[]){f_collect_sinks((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_creq((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), ei_field(v_sm, "names"), ei_field(v_sm, "flowset"), v_cret}, 5);
  { Value _m = f_conf_stmts((const Value[]){v_ss, ei_int(0), ei_enumv("Cst", (Value[]){ei_list(0, 0), ei_list(0, 0), ei_int(0)}, 3), v_rq});
  if (strcmp(ei_enum_tag(_m), "Cst") == 0) {
    Value v_cn = ei_payload(_m, 0);
    Value v_cv = ei_payload(_m, 1);
    Value v_b = ei_payload(_m, 2);
  if (ei_truthy(ei_gt(v_b, ei_int(0)))) {
  return ei_int(1);
  } else {
  return ei_int(0);
  }
  }
  }
  }
  else {
  return ei_int(0);
  }
  }
  return ei_unit();
}
Value f_prog_stmts(const Value *argv) {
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
Value f_collect_imports(const Value *argv) {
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
  return f_collect_imports((const Value[]){v_stmts, ei_add(v_i, ei_int(1)), v_loaded, v_defs});
  } else {
  Value v_modstmts = f_prog_stmts((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){ei_loadSource(v_m)})})});
  { Value _m = f_collect_imports((const Value[]){v_modstmts, ei_int(0), ei_append(v_loaded, v_m), v_defs});
  if (strcmp(ei_enum_tag(_m), "IRc") == 0) {
    Value v_loaded2 = ei_payload(_m, 0);
    Value v_defs2 = ei_payload(_m, 1);
  return f_collect_imports((const Value[]){v_stmts, ei_add(v_i, ei_int(1)), v_loaded2, ei_concat(v_defs2, v_modstmts)});
  }
  }
  }
  }
  else {
  return f_collect_imports((const Value[]){v_stmts, ei_add(v_i, ei_int(1)), v_loaded, v_defs});
  }
  }
  }
  return ei_unit();
}
Value f_resolve_all(const Value *argv) {
  (void)argv;
  Value v_mainsrc = argv[0];
  Value v_mainstmts = f_prog_stmts((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){v_mainsrc})})});
  { Value _m = f_collect_imports((const Value[]){v_mainstmts, ei_int(0), ei_list(0, 0), ei_list(0, 0)});
  if (strcmp(ei_enum_tag(_m), "IRc") == 0) {
    Value v_loaded = ei_payload(_m, 0);
    Value v_defs = ei_payload(_m, 1);
  return ei_concat(v_defs, v_mainstmts);
  }
  }
  return ei_unit();
}
Value f_wf_builtin(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  return ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_nm, ei_str("len"))) || ei_truthy(ei_eq(v_nm, ei_str("append"))))) || ei_truthy(ei_eq(v_nm, ei_str("has_key"))))) || ei_truthy(ei_eq(v_nm, ei_str("get_or"))))) || ei_truthy(ei_eq(v_nm, ei_str("keys"))))) || ei_truthy(ei_eq(v_nm, ei_str("values"))))) || ei_truthy(ei_eq(v_nm, ei_str("substring"))))) || ei_truthy(ei_eq(v_nm, ei_str("index_of"))))) || ei_truthy(ei_eq(v_nm, ei_str("contains"))))) || ei_truthy(ei_eq(v_nm, ei_str("starts_with"))))) || ei_truthy(ei_eq(v_nm, ei_str("ends_with"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_upper"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_lower"))))) || ei_truthy(ei_eq(v_nm, ei_str("trim"))))) || ei_truthy(ei_eq(v_nm, ei_str("replace"))))) || ei_truthy(ei_eq(v_nm, ei_str("split"))))) || ei_truthy(ei_eq(v_nm, ei_str("loadSource"))))) || ei_truthy(ei_eq(v_nm, ei_str("abs"))))) || ei_truthy(ei_eq(v_nm, ei_str("min"))))) || ei_truthy(ei_eq(v_nm, ei_str("max"))))) || ei_truthy(ei_eq(v_nm, ei_str("mod"))))) || ei_truthy(ei_eq(v_nm, ei_str("concat"))))) || ei_truthy(ei_eq(v_nm, ei_str("writeFile"))))) || ei_truthy(ei_eq(v_nm, ei_str("listDir"))))) || ei_truthy(ei_eq(v_nm, ei_str("makeDir"))))) || ei_truthy(ei_eq(v_nm, ei_str("fileExists"))))) || ei_truthy(ei_eq(v_nm, ei_str("readPath"))))) || ei_truthy(ei_eq(v_nm, ei_str("getEnv"))))) || ei_truthy(ei_eq(v_nm, ei_str("runCmd"))))) || ei_truthy(ei_eq(v_nm, ei_str("int_to_str"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_dec"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_int"))));
  return ei_unit();
}
Value f_wf_decl_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_acc;
  } else {
  return f_wf_decl_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), ei_concat(v_acc, ei_field(ei_index(v_arms, v_i), "binds"))})});
  }
  return ei_unit();
}
Value f_wf_decl_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Grant") == 0) {
    Value v_names = ei_payload(_m, 0);
    Value v_mods = ei_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_concat(v_acc, v_names)});
  }
  else if (strcmp(ei_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = ei_payload(_m, 0);
    Value v_vnames = ei_payload(_m, 1);
    Value v_ptypes = ei_payload(_m, 2);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_concat(ei_append(v_acc, v_tname), v_vnames)});
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_fbody = ei_payload(_m, 2);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_fbody, ei_int(0), ei_concat(ei_append(v_acc, v_fname), v_ps)})});
  }
  else if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_nm)});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_nm)});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_eb, ei_int(0), f_wf_decl_stmts((const Value[]){v_tb, ei_int(0), v_acc})})});
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_wb, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_stmts((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_wf_decl_arms((const Value[]){v_arms, ei_int(0), v_acc})});
  }
  else {
  return f_wf_decl_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_wf_known(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_decls = argv[1];
  if (ei_truthy(f_includes((const Value[]){v_decls, v_nm}))) {
  return ei_bool(1);
  } else {
  return f_wf_builtin((const Value[]){v_nm});
  }
  return ei_unit();
}
Value f_wf_call(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_ln = argv[2];
  Value v_ss = argv[3];
  Value v_decls = argv[4];
  Value v_fnames = argv[5];
  if (ei_truthy(f_includes((const Value[]){v_fnames, v_nm}))) {
  Value v_np = ei_len(f_find_fn_params((const Value[]){v_ss, v_nm, ei_int(0)}));
  if (ei_truthy(ei_eq(ei_len(v_ar), v_np))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("line "), f_int_to_str((const Value[]){v_ln})), ei_str(": wrong number of arguments to '")), v_nm), ei_str("': expected ")), f_int_to_str((const Value[]){v_np})), ei_str(", got ")), f_int_to_str((const Value[]){ei_len(v_ar)}));
  }
  } else {
  if (ei_truthy(f_wf_known((const Value[]){v_nm, v_decls}))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_str("call to undefined function '"), v_nm), ei_str("'"));
  }
  }
  return ei_unit();
}
Value f_wf_exprs(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_ss = argv[2];
  Value v_decls = argv[3];
  Value v_fnames = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_str("");
  } else {
  Value v_x = f_wf_expr((const Value[]){ei_index(v_ar, v_i), v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_exprs((const Value[]){v_ar, ei_add(v_i, ei_int(1)), v_ss, v_decls, v_fnames});
  }
  }
  return ei_unit();
}
Value f_wf_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_ss = argv[1];
  Value v_decls = argv[2];
  Value v_fnames = argv[3];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  if (ei_truthy(f_wf_known((const Value[]){v_nm, v_decls}))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_str("undefined name '"), v_nm), ei_str("'"));
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_a = f_wf_call((const Value[]){v_nm, v_ar, v_ln, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_a, ei_str("")))) {
  return v_a;
  } else {
  return f_wf_exprs((const Value[]){v_ar, ei_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  Value v_x = f_wf_expr((const Value[]){v_l, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_expr((const Value[]){v_r, v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_e2 = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_wf_expr((const Value[]){v_e2, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_wf_exprs((const Value[]){v_fvals, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_wf_exprs((const Value[]){v_elems, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = ei_payload(_m, 0);
    Value v_vx = ei_payload(_m, 1);
  Value v_x = f_wf_exprs((const Value[]){v_kx, ei_int(0), v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_exprs((const Value[]){v_vx, ei_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  Value v_x = f_wf_expr((const Value[]){v_cont, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_expr((const Value[]){v_idx, v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_wf_expr((const Value[]){v_rec, v_ss, v_decls, v_fnames});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_wf_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_ss = argv[2];
  Value v_decls = argv[3];
  Value v_fnames = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_str("");
  } else {
  Value v_x = f_wf_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_ss, v_decls, v_fnames});
  }
  }
  return ei_unit();
}
Value f_wf_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_ss = argv[2];
  Value v_decls = argv[3];
  Value v_fnames = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_str("");
  } else {
  Value v_here = f_wf_stmt((const Value[]){ei_index(v_body, v_i), v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_here, ei_str("")))) {
  return v_here;
  } else {
  return f_wf_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_ss, v_decls, v_fnames});
  }
  }
  return ei_unit();
}
Value f_wf_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_ss = argv[1];
  Value v_decls = argv[2];
  Value v_fnames = argv[3];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_wf_expr((const Value[]){v_e, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_wf_expr((const Value[]){v_e, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_wf_expr((const Value[]){v_e, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_a = f_wf_call((const Value[]){v_nm, v_ar, v_ln, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_a, ei_str("")))) {
  return v_a;
  } else {
  return f_wf_exprs((const Value[]){v_ar, ei_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  Value v_x = f_wf_expr((const Value[]){v_c, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  Value v_y = f_wf_stmts((const Value[]){v_tb, ei_int(0), v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_y, ei_str("")))) {
  return v_y;
  } else {
  return f_wf_stmts((const Value[]){v_eb, ei_int(0), v_ss, v_decls, v_fnames});
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  Value v_x = f_wf_expr((const Value[]){v_c, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_stmts((const Value[]){v_wb, ei_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_bd, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_bd, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_bd, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_wf_stmts((const Value[]){v_bd, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  Value v_x = f_wf_expr((const Value[]){v_scrut, v_ss, v_decls, v_fnames});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_wf_arms((const Value[]){v_arms, ei_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_fbody = ei_payload(_m, 2);
  return f_wf_stmts((const Value[]){v_fbody, ei_int(0), v_ss, v_decls, v_fnames});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_wellformed(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_ss, ei_int(0), v_ss, f_wf_decl_stmts((const Value[]){v_ss, ei_int(0), ei_list(0, 0)}), f_collect_fnames((const Value[]){v_ss, ei_int(0), ei_list(0, 0)})});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_tc_btype(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_nm, ei_str("len"))) || ei_truthy(ei_eq(v_nm, ei_str("index_of"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_int")))))) {
  return ei_str("int");
  } else {
  if (ei_truthy(ei_eq(v_nm, ei_str("to_dec")))) {
  return ei_str("dec");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_nm, ei_str("substring"))) || ei_truthy(ei_eq(v_nm, ei_str("to_upper"))))) || ei_truthy(ei_eq(v_nm, ei_str("to_lower"))))) || ei_truthy(ei_eq(v_nm, ei_str("trim"))))) || ei_truthy(ei_eq(v_nm, ei_str("replace")))))) {
  return ei_str("str");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_nm, ei_str("has_key"))) || ei_truthy(ei_eq(v_nm, ei_str("contains"))))) || ei_truthy(ei_eq(v_nm, ei_str("starts_with"))))) || ei_truthy(ei_eq(v_nm, ei_str("ends_with"))))) || ei_truthy(ei_eq(v_nm, ei_str("fileExists")))))) {
  return ei_str("bool");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_nm, ei_str("keys"))) || ei_truthy(ei_eq(v_nm, ei_str("values"))))) || ei_truthy(ei_eq(v_nm, ei_str("split"))))) || ei_truthy(ei_eq(v_nm, ei_str("listDir"))))) || ei_truthy(ei_eq(v_nm, ei_str("append")))))) {
  return ei_str("list");
  } else {
  return ei_str("any");
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_tc_isrec(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (ei_truthy(ei_eq(v_t, ei_str("rec")))) {
  return ei_bool(1);
  } else {
  return ei_starts_with(v_t, ei_str("rec:"));
  }
  return ei_unit();
}
Value f_tc_islist(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (ei_truthy(ei_eq(v_t, ei_str("list")))) {
  return ei_bool(1);
  } else {
  return ei_starts_with(v_t, ei_str("list:"));
  }
  return ei_unit();
}
Value f_tc_coarse(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (ei_truthy(f_tc_isrec((const Value[]){v_t}))) {
  return ei_str("rec");
  } else {
  return v_t;
  }
  return ei_unit();
}
Value f_tc_rec_has(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  Value v_f = argv[1];
  if (ei_truthy(ei_eq(v_t, ei_str("rec")))) {
  return ei_bool(1);
  } else {
  return ei_contains(v_t, ei_add(ei_add(ei_str("|"), v_f), ei_str("=")));
  }
  return ei_unit();
}
Value f_tc_rec_ftype(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  Value v_f = argv[1];
  if (ei_truthy(ei_eq(f_tc_rec_has((const Value[]){v_t, v_f}), ei_bool(0)))) {
  return ei_str("any");
  } else {
  if (ei_truthy(ei_eq(v_t, ei_str("rec")))) {
  return ei_str("any");
  } else {
  Value v_k = ei_add(ei_add(ei_str("|"), v_f), ei_str("="));
  Value v_rest = ei_substring(v_t, ei_add(ei_index_of(v_t, v_k), ei_len(v_k)), ei_len(v_t));
  return ei_substring(v_rest, ei_int(0), ei_index_of(v_rest, ei_str("|")));
  }
  }
  return ei_unit();
}
Value f_tc_list_elem(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (ei_truthy(ei_starts_with(v_t, ei_str("list:")))) {
  return ei_substring(v_t, ei_int(5), ei_len(v_t));
  } else {
  return ei_str("any");
  }
  return ei_unit();
}
Value f_tc_disp(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (ei_truthy(ei_eq(v_t, ei_str("int")))) {
  return ei_str("a number");
  } else {
  if (ei_truthy(ei_eq(v_t, ei_str("dec")))) {
  return ei_str("a decimal");
  } else {
  if (ei_truthy(ei_eq(v_t, ei_str("str")))) {
  return ei_str("a string");
  } else {
  if (ei_truthy(ei_eq(v_t, ei_str("bool")))) {
  return ei_str("a bool");
  } else {
  if (ei_truthy(f_tc_islist((const Value[]){v_t}))) {
  return ei_str("a list");
  } else {
  if (ei_truthy(ei_eq(v_t, ei_str("map")))) {
  return ei_str("a map");
  } else {
  if (ei_truthy(f_tc_isrec((const Value[]){v_t}))) {
  return ei_str("a record");
  } else {
  return ei_str("a value");
  }
  }
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_tc_recstr_s(const Value *argv) {
  (void)argv;
  Value v_fnames = argv[0];
  Value v_fvals = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_fnames)))) {
  return v_acc;
  } else {
  return f_tc_recstr_s((const Value[]){v_fnames, v_fvals, ei_add(v_i, ei_int(1)), ei_add(ei_add(ei_add(ei_add(v_acc, ei_index(v_fnames, v_i)), ei_str("=")), f_tc_coarse((const Value[]){f_tc_shallow((const Value[]){ei_index(v_fvals, v_i)})})), ei_str("|"))});
  }
  return ei_unit();
}
Value f_tc_recstr_e(const Value *argv) {
  (void)argv;
  Value v_fnames = argv[0];
  Value v_fvals = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  Value v_pairs = argv[4];
  Value v_fnrets = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_fnames)))) {
  return v_acc;
  } else {
  return f_tc_recstr_e((const Value[]){v_fnames, v_fvals, ei_add(v_i, ei_int(1)), ei_add(ei_add(ei_add(ei_add(v_acc, ei_index(v_fnames, v_i)), ei_str("=")), f_tc_coarse((const Value[]){f_tc_etype((const Value[]){ei_index(v_fvals, v_i), v_pairs, v_fnrets})})), ei_str("|")), v_pairs, v_fnrets});
  }
  return ei_unit();
}
Value f_tc_allsame(const Value *argv) {
  (void)argv;
  Value v_elems = argv[0];
  Value v_i = argv[1];
  Value v_t = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_elems)))) {
  return v_t;
  } else {
  if (ei_truthy(ei_eq(f_tc_shallow((const Value[]){ei_index(v_elems, v_i)}), v_t))) {
  return f_tc_allsame((const Value[]){v_elems, ei_add(v_i, ei_int(1)), v_t});
  } else {
  return ei_str("mixed");
  }
  }
  return ei_unit();
}
Value f_tc_listty(const Value *argv) {
  (void)argv;
  Value v_elems = argv[0];
  if (ei_truthy(ei_eq(ei_len(v_elems), ei_int(0)))) {
  return ei_str("list");
  } else {
  Value v_t0 = f_tc_shallow((const Value[]){ei_index(v_elems, ei_int(0))});
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_t0, ei_str("int"))) || ei_truthy(ei_eq(v_t0, ei_str("str"))))) || ei_truthy(ei_eq(v_t0, ei_str("bool")))))) {
  if (ei_truthy(ei_eq(f_tc_allsame((const Value[]){v_elems, ei_int(1), v_t0}), v_t0))) {
  return ei_add(ei_str("list:"), v_t0);
  } else {
  return ei_str("list");
  }
  } else {
  return ei_str("list");
  }
  }
  return ei_unit();
}
Value f_tc_shallow(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_str("int");
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_str("dec");
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_str("str");
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_str("bool");
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  return f_tc_btype((const Value[]){v_nm});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_tc_recstr_s((const Value[]){v_rfn, v_fvals, ei_int(0), ei_str("rec:|")});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_tc_listty((const Value[]){v_elems});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = ei_payload(_m, 0);
    Value v_vx = ei_payload(_m, 1);
  return ei_str("map");
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_op, ei_str("+")))) {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(f_tc_shallow((const Value[]){v_l}), ei_str("int"))) && ei_truthy(ei_eq(f_tc_shallow((const Value[]){v_r}), ei_str("int")))))) {
  return ei_str("int");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(f_tc_shallow((const Value[]){v_l}), ei_str("dec"))) && ei_truthy(ei_eq(f_tc_shallow((const Value[]){v_r}), ei_str("dec")))))) {
  return ei_str("dec");
  } else {
  return ei_str("any");
  }
  }
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("/")))) {
  return ei_str("dec");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("-"))) || ei_truthy(ei_eq(v_op, ei_str("*"))))) && ei_truthy(ei_eq(f_tc_shallow((const Value[]){v_l}), ei_str("dec"))))) && ei_truthy(ei_eq(f_tc_shallow((const Value[]){v_r}), ei_str("dec")))))) {
  return ei_str("dec");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("-"))) || ei_truthy(ei_eq(v_op, ei_str("*")))))) {
  return ei_str("int");
  } else {
  return ei_str("bool");
  }
  }
  }
  }
  }
  else {
  return ei_str("any");
  }
  }
  return ei_unit();
}
Value f_tc_collect_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_acc;
  } else {
  return f_tc_collect_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_acc})});
  }
  return ei_unit();
}
Value f_tc_collect(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"nm", "ty", "rhs"}, (Value[]){v_nm, f_tc_shallow((const Value[]){v_e}), v_e}, 3))});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"nm", "ty", "rhs"}, (Value[]){v_nm, f_tc_shallow((const Value[]){v_e}), v_e}, 3))});
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_fbody = ei_payload(_m, 2);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_acc});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){v_eb, ei_int(0), f_tc_collect((const Value[]){v_tb, ei_int(0), v_acc})})});
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){v_wb, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_collect_arms((const Value[]){v_arms, ei_int(0), v_acc})});
  }
  else {
  return f_tc_collect((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_tc_refine(const Value *argv) {
  (void)argv;
  Value v_pairs = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_base = argv[3];
  Value v_fnrets = argv[4];
  if (ei_truthy(ei_ge(v_i, ei_len(v_pairs)))) {
  return v_acc;
  } else {
  Value v_en = ei_index(v_pairs, v_i);
  if (ei_truthy(ei_eq(ei_field(v_en, "ty"), ei_str("any")))) {
  return f_tc_refine((const Value[]){v_pairs, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"nm", "ty", "rhs"}, (Value[]){ei_field(v_en, "nm"), f_tc_etype((const Value[]){ei_field(v_en, "rhs"), v_base, v_fnrets}), ei_field(v_en, "rhs")}, 3)), v_base, v_fnrets});
  } else {
  return f_tc_refine((const Value[]){v_pairs, ei_add(v_i, ei_int(1)), ei_append(v_acc, v_en), v_base, v_fnrets});
  }
  }
  return ei_unit();
}
Value f_tc_vtype(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_pairs = argv[1];
  Value v_i = argv[2];
  Value v_sofar = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_pairs)))) {
  if (ei_truthy(ei_eq(v_sofar, ei_str("")))) {
  return ei_str("any");
  } else {
  return v_sofar;
  }
  } else {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_pairs, v_i), "nm"), v_nm))) {
  if (ei_truthy(ei_eq(v_sofar, ei_str("")))) {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, ei_add(v_i, ei_int(1)), ei_field(ei_index(v_pairs, v_i), "ty")});
  } else {
  if (ei_truthy(ei_eq(v_sofar, ei_field(ei_index(v_pairs, v_i), "ty")))) {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, ei_add(v_i, ei_int(1)), v_sofar});
  } else {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, ei_add(v_i, ei_int(1)), ei_str("any")});
  }
  }
  } else {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, ei_add(v_i, ei_int(1)), v_sofar});
  }
  }
  return ei_unit();
}
Value f_tc_fnret_lookup(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_fnrets = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_fnrets)))) {
  return ei_str("any");
  } else {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_fnrets, v_i), "nm"), v_nm))) {
  return ei_field(ei_index(v_fnrets, v_i), "ty");
  } else {
  return f_tc_fnret_lookup((const Value[]){v_nm, v_fnrets, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_tc_agree(const Value *argv) {
  (void)argv;
  Value v_types = argv[0];
  Value v_i = argv[1];
  Value v_sofar = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_types)))) {
  if (ei_truthy(ei_eq(v_sofar, ei_str("")))) {
  return ei_str("any");
  } else {
  return v_sofar;
  }
  } else {
  if (ei_truthy(ei_eq(ei_index(v_types, v_i), ei_str("any")))) {
  return ei_str("any");
  } else {
  if (ei_truthy(ei_eq(v_sofar, ei_str("")))) {
  return f_tc_agree((const Value[]){v_types, ei_add(v_i, ei_int(1)), ei_index(v_types, v_i)});
  } else {
  if (ei_truthy(ei_eq(v_sofar, ei_index(v_types, v_i)))) {
  return f_tc_agree((const Value[]){v_types, ei_add(v_i, ei_int(1)), v_sofar});
  } else {
  return ei_str("any");
  }
  }
  }
  }
  return ei_unit();
}
Value f_tc_rets_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_pairs = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_acc;
  } else {
  return f_tc_rets_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  return ei_unit();
}
Value f_tc_rets(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_pairs = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, f_tc_etype((const Value[]){v_e, v_pairs, ei_list(0, 0)})), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){v_eb, ei_int(0), f_tc_rets((const Value[]){v_tb, ei_int(0), v_acc, v_pairs}), v_pairs}), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){v_wb, ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){v_bd, ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){v_bd, ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){v_bd, ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets((const Value[]){v_bd, ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_tc_rets_arms((const Value[]){v_arms, ei_int(0), v_acc, v_pairs}), v_pairs});
  }
  else {
  return f_tc_rets((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_acc, v_pairs});
  }
  }
  }
  return ei_unit();
}
Value f_tc_fnret(const Value *argv) {
  (void)argv;
  Value v_fbody = argv[0];
  Value v_p = f_tc_collect((const Value[]){v_fbody, ei_int(0), ei_list(0, 0)});
  return f_tc_agree((const Value[]){f_tc_rets((const Value[]){v_fbody, ei_int(0), ei_list(0, 0), v_p}), ei_int(0), ei_str("")});
  return ei_unit();
}
Value f_tc_fnrets(const Value *argv) {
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
    Value v_fbody = ei_payload(_m, 2);
  return f_tc_fnrets((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"nm", "ty"}, (Value[]){v_fname, f_tc_fnret((const Value[]){v_fbody})}, 2))});
  }
  else {
  return f_tc_fnrets((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_tc_etype(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_pairs = argv[1];
  Value v_fnrets = argv[2];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "IntLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_str("int");
  }
  else if (strcmp(ei_enum_tag(_m), "DecLit") == 0) {
    Value v_v = ei_payload(_m, 0);
  return ei_str("dec");
  }
  else if (strcmp(ei_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = ei_payload(_m, 0);
  return ei_str("str");
  }
  else if (strcmp(ei_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = ei_payload(_m, 0);
  return ei_str("bool");
  }
  else if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = ei_payload(_m, 0);
  return f_tc_vtype((const Value[]){v_nm, v_pairs, ei_int(0), ei_str("")});
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
  Value v_bt = f_tc_btype((const Value[]){v_nm});
  if (ei_truthy(ei_ne(v_bt, ei_str("any")))) {
  return v_bt;
  } else {
  return f_tc_fnret_lookup((const Value[]){v_nm, v_fnrets, ei_int(0)});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_tc_recstr_e((const Value[]){v_rfn, v_fvals, ei_int(0), ei_str("rec:|"), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_tc_listty((const Value[]){v_elems});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = ei_payload(_m, 0);
    Value v_vx = ei_payload(_m, 1);
  return ei_str("map");
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
  return f_tc_list_elem((const Value[]){f_tc_etype((const Value[]){v_cont, v_pairs, v_fnrets})});
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
  return f_tc_rec_ftype((const Value[]){f_tc_etype((const Value[]){v_rec, v_pairs, v_fnrets}), v_fname});
  }
  else if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
  if (ei_truthy(ei_eq(v_op, ei_str("+")))) {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets}), ei_str("int"))) && ei_truthy(ei_eq(f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets}), ei_str("int")))))) {
  return ei_str("int");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets}), ei_str("dec"))) && ei_truthy(ei_eq(f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets}), ei_str("dec")))))) {
  return ei_str("dec");
  } else {
  return ei_str("any");
  }
  }
  } else {
  if (ei_truthy(ei_eq(v_op, ei_str("/")))) {
  return ei_str("dec");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("-"))) || ei_truthy(ei_eq(v_op, ei_str("*"))))) && ei_truthy(ei_eq(f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets}), ei_str("dec"))))) && ei_truthy(ei_eq(f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets}), ei_str("dec")))))) {
  return ei_str("dec");
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("-"))) || ei_truthy(ei_eq(v_op, ei_str("*")))))) {
  return ei_str("int");
  } else {
  return ei_str("bool");
  }
  }
  }
  }
  }
  else {
  return ei_str("any");
  }
  }
  return ei_unit();
}
Value f_tc_at(const Value *argv) {
  (void)argv;
  Value v_ln = argv[0];
  Value v_msg = argv[1];
  if (ei_truthy(ei_eq(v_msg, ei_str("")))) {
  return ei_str("");
  } else {
  if (ei_truthy(ei_eq(v_ln, ei_int(0)))) {
  return v_msg;
  } else {
  return ei_add(ei_add(ei_add(ei_str("line "), f_int_to_str((const Value[]){v_ln})), ei_str(": ")), v_msg);
  }
  }
  return ei_unit();
}
Value f_tc_bin(const Value *argv) {
  (void)argv;
  Value v_op = argv[0];
  Value v_l = argv[1];
  Value v_r = argv[2];
  Value v_pairs = argv[3];
  Value v_fnrets = argv[4];
  Value v_tl = f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets});
  Value v_tr = f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets});
  if (ei_truthy(ei_eq(v_op, ei_str("/")))) {
  if (ei_truthy(ei_bool(ei_truthy(ei_ne(v_tl, ei_str("dec"))) && ei_truthy(ei_ne(v_tl, ei_str("any")))))) {
  return ei_add(ei_str("type error: division '/' needs decimals, got "), f_tc_disp((const Value[]){v_tl}));
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_ne(v_tr, ei_str("dec"))) && ei_truthy(ei_ne(v_tr, ei_str("any")))))) {
  return ei_add(ei_str("type error: division '/' needs decimals, got "), f_tc_disp((const Value[]){v_tr}));
  } else {
  return ei_str("");
  }
  }
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str("-"))) || ei_truthy(ei_eq(v_op, ei_str("*")))))) {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_ne(v_tl, ei_str("int"))) && ei_truthy(ei_ne(v_tl, ei_str("dec"))))) && ei_truthy(ei_ne(v_tl, ei_str("any")))))) {
  return ei_add(ei_add(ei_add(ei_str("type error: arithmetic '"), v_op), ei_str("' needs numbers, got ")), f_tc_disp((const Value[]){v_tl}));
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_ne(v_tr, ei_str("int"))) && ei_truthy(ei_ne(v_tr, ei_str("dec"))))) && ei_truthy(ei_ne(v_tr, ei_str("any")))))) {
  return ei_add(ei_add(ei_add(ei_str("type error: arithmetic '"), v_op), ei_str("' needs numbers, got ")), f_tc_disp((const Value[]){v_tr}));
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_ne(v_tl, ei_str("any"))) && ei_truthy(ei_ne(v_tr, ei_str("any"))))) && ei_truthy(ei_ne(v_tl, v_tr))))) {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("type error: arithmetic '"), v_op), ei_str("' mixes ")), f_tc_disp((const Value[]){v_tl})), ei_str(" and ")), f_tc_disp((const Value[]){v_tr}));
  } else {
  return ei_str("");
  }
  }
  }
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_op, ei_str(">"))) || ei_truthy(ei_eq(v_op, ei_str("<"))))) || ei_truthy(ei_eq(v_op, ei_str(">="))))) || ei_truthy(ei_eq(v_op, ei_str("<=")))))) {
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_tl, ei_str("int"))) || ei_truthy(ei_eq(v_tl, ei_str("str"))))) || ei_truthy(ei_eq(v_tl, ei_str("bool"))))) || ei_truthy(ei_eq(v_tl, ei_str("dec"))))) && ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_tr, ei_str("int"))) || ei_truthy(ei_eq(v_tr, ei_str("str"))))) || ei_truthy(ei_eq(v_tr, ei_str("bool"))))) || ei_truthy(ei_eq(v_tr, ei_str("dec"))))))) && ei_truthy(ei_ne(v_tl, v_tr))))) {
  return ei_add(ei_add(ei_add(ei_str("type error: comparing "), f_tc_disp((const Value[]){v_tl})), ei_str(" with ")), f_tc_disp((const Value[]){v_tr}));
  } else {
  return ei_str("");
  }
  } else {
  return ei_str("");
  }
  }
  }
  return ei_unit();
}
Value f_tc_exprs(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_pairs = argv[2];
  Value v_fnrets = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_ar)))) {
  return ei_str("");
  } else {
  Value v_x = f_tc_expr((const Value[]){ei_index(v_ar, v_i), v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_tc_exprs((const Value[]){v_ar, ei_add(v_i, ei_int(1)), v_pairs, v_fnrets});
  }
  }
  return ei_unit();
}
Value f_tc_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_pairs = argv[1];
  Value v_fnrets = argv[2];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Bin") == 0) {
    Value v_op = ei_payload(_m, 0);
    Value v_l = ei_payload(_m, 1);
    Value v_r = ei_payload(_m, 2);
    Value v_ln = ei_payload(_m, 3);
  Value v_a = f_tc_expr((const Value[]){v_l, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_a, ei_str("")))) {
  return v_a;
  } else {
  Value v_b = f_tc_expr((const Value[]){v_r, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_b, ei_str("")))) {
  return v_b;
  } else {
  return f_tc_at((const Value[]){v_ln, f_tc_bin((const Value[]){v_op, v_l, v_r, v_pairs, v_fnrets})});
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_t = f_tc_vtype((const Value[]){v_nm, v_pairs, ei_int(0), ei_str("")});
  if (ei_truthy(ei_ne(v_t, ei_str("any")))) {
  return f_tc_at((const Value[]){v_ln, ei_add(ei_add(ei_add(ei_add(ei_str("type error: calling '"), v_nm), ei_str("', which is ")), f_tc_disp((const Value[]){v_t})), ei_str(", not a function"))});
  } else {
  return f_tc_exprs((const Value[]){v_ar, ei_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = ei_payload(_m, 0);
    Value v_idx = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_a = f_tc_expr((const Value[]){v_cont, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_a, ei_str("")))) {
  return v_a;
  } else {
  Value v_b = f_tc_expr((const Value[]){v_idx, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_b, ei_str("")))) {
  return v_b;
  } else {
  Value v_tc = f_tc_etype((const Value[]){v_cont, v_pairs, v_fnrets});
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_tc, ei_str("any"))) || ei_truthy(f_tc_islist((const Value[]){v_tc})))) || ei_truthy(ei_eq(v_tc, ei_str("map")))))) {
  return ei_str("");
  } else {
  return f_tc_at((const Value[]){v_ln, ei_add(ei_add(ei_str("type error: indexing "), f_tc_disp((const Value[]){v_tc})), ei_str(" (only lists and maps are indexable)"))});
  }
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = ei_payload(_m, 0);
    Value v_fname = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_a = f_tc_expr((const Value[]){v_rec, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_a, ei_str("")))) {
  return v_a;
  } else {
  Value v_tr = f_tc_etype((const Value[]){v_rec, v_pairs, v_fnrets});
  if (ei_truthy(ei_eq(v_tr, ei_str("any")))) {
  return ei_str("");
  } else {
  if (ei_truthy(f_tc_isrec((const Value[]){v_tr}))) {
  if (ei_truthy(f_tc_rec_has((const Value[]){v_tr, v_fname}))) {
  return ei_str("");
  } else {
  return f_tc_at((const Value[]){v_ln, ei_add(ei_add(ei_str("type error: record has no field '"), v_fname), ei_str("'"))});
  }
  } else {
  return f_tc_at((const Value[]){v_ln, ei_add(ei_add(ei_add(ei_str("type error: field access '."), v_fname), ei_str("' on ")), f_tc_disp((const Value[]){v_tr}))});
  }
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_e2 = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return f_tc_expr((const Value[]){v_e2, v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = ei_payload(_m, 0);
    Value v_fvals = ei_payload(_m, 1);
  return f_tc_exprs((const Value[]){v_fvals, ei_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = ei_payload(_m, 0);
  return f_tc_exprs((const Value[]){v_elems, ei_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = ei_payload(_m, 0);
    Value v_vx = ei_payload(_m, 1);
  Value v_a = f_tc_exprs((const Value[]){v_kx, ei_int(0), v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_a, ei_str("")))) {
  return v_a;
  } else {
  return f_tc_exprs((const Value[]){v_vx, ei_int(0), v_pairs, v_fnrets});
  }
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_tc_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_pairs = argv[2];
  Value v_fnrets = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_str("");
  } else {
  Value v_x = f_tc_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_tc_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_pairs, v_fnrets});
  }
  }
  return ei_unit();
}
Value f_tc_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_pairs = argv[2];
  Value v_fnrets = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_str("");
  } else {
  Value v_here = f_tc_stmt((const Value[]){ei_index(v_body, v_i), v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_here, ei_str("")))) {
  return v_here;
  } else {
  return f_tc_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_pairs, v_fnrets});
  }
  }
  return ei_unit();
}
Value f_tc_scope(const Value *argv) {
  (void)argv;
  Value v_fbody = argv[0];
  Value v_fnrets = argv[1];
  Value v_p1 = f_tc_collect((const Value[]){v_fbody, ei_int(0), ei_list(0, 0)});
  return f_tc_stmts((const Value[]){v_fbody, ei_int(0), f_tc_refine((const Value[]){v_p1, ei_int(0), ei_list(0, 0), v_p1, v_fnrets}), v_fnrets});
  return ei_unit();
}
Value f_tc_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_pairs = argv[1];
  Value v_fnrets = argv[2];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_tc_expr((const Value[]){v_e, v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_tc_expr((const Value[]){v_e, v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Ret") == 0) {
    Value v_e = ei_payload(_m, 0);
  return f_tc_expr((const Value[]){v_e, v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Call") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_ar = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_t = f_tc_vtype((const Value[]){v_nm, v_pairs, ei_int(0), ei_str("")});
  if (ei_truthy(ei_ne(v_t, ei_str("any")))) {
  return f_tc_at((const Value[]){v_ln, ei_add(ei_add(ei_add(ei_add(ei_str("type error: calling '"), v_nm), ei_str("', which is ")), f_tc_disp((const Value[]){v_t})), ei_str(", not a function"))});
  } else {
  return f_tc_exprs((const Value[]){v_ar, ei_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  Value v_x = f_tc_expr((const Value[]){v_c, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  Value v_y = f_tc_stmts((const Value[]){v_tb, ei_int(0), v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_y, ei_str("")))) {
  return v_y;
  } else {
  return f_tc_stmts((const Value[]){v_eb, ei_int(0), v_pairs, v_fnrets});
  }
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  Value v_x = f_tc_expr((const Value[]){v_c, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_tc_stmts((const Value[]){v_wb, ei_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_stmts((const Value[]){v_bd, ei_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_stmts((const Value[]){v_bd, ei_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_tc_stmts((const Value[]){v_bd, ei_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_tc_stmts((const Value[]){v_bd, ei_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  Value v_x = f_tc_expr((const Value[]){v_scrut, v_pairs, v_fnrets});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_tc_arms((const Value[]){v_arms, ei_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_fbody = ei_payload(_m, 2);
  return f_tc_scope((const Value[]){v_fbody, v_fnrets});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_typecheck(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  Value v_fr = f_tc_fnrets((const Value[]){v_ss, ei_int(0), ei_list(0, 0)});
  return f_tc_scope((const Value[]){v_ss, v_fr});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_ex_typemap(const Value *argv) {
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
  return f_ex_typemap((const Value[]){v_ss, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"tn", "vs"}, (Value[]){v_tname, v_vnames}, 2))});
  }
  else {
  return f_ex_typemap((const Value[]){v_ss, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_ex_variants(const Value *argv) {
  (void)argv;
  Value v_tn = argv[0];
  Value v_tmap = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_tmap)))) {
  return ei_list(0, 0);
  } else {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_tmap, v_i), "tn"), v_tn))) {
  return ei_field(ei_index(v_tmap, v_i), "vs");
  } else {
  return f_ex_variants((const Value[]){v_tn, v_tmap, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_ex_extract_ty(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  { Value _m = v_e;
  if (strcmp(ei_enum_tag(_m), "Extract") == 0) {
    Value v_ty = ei_payload(_m, 0);
    Value v_inner = ei_payload(_m, 1);
    Value v_conf = ei_payload(_m, 2);
  return v_ty;
  }
  else {
  return ei_str("*");
  }
  }
  return ei_unit();
}
Value f_ex_binds_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return v_acc;
  } else {
  return f_ex_binds_arms((const Value[]){v_arms, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_acc})});
  }
  return ei_unit();
}
Value f_ex_binds(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = ei_index(v_body, v_i);
  if (strcmp(ei_enum_tag(_m), "Let") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"nm", "ty"}, (Value[]){v_nm, f_ex_extract_ty((const Value[]){v_e})}, 2))});
  }
  else if (strcmp(ei_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = ei_payload(_m, 0);
    Value v_e = ei_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), ei_append(v_acc, ei_rec((const char*[]){"nm", "ty"}, (Value[]){v_nm, f_ex_extract_ty((const Value[]){v_e})}, 2))});
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){v_eb, ei_int(0), f_ex_binds((const Value[]){v_tb, ei_int(0), v_acc})})});
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){v_wb, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds((const Value[]){v_bd, ei_int(0), v_acc})});
  }
  else if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), f_ex_binds_arms((const Value[]){v_arms, ei_int(0), v_acc})});
  }
  else {
  return f_ex_binds((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_acc});
  }
  }
  }
  return ei_unit();
}
Value f_ex_vtype(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_binds = argv[1];
  Value v_i = argv[2];
  Value v_sofar = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_binds)))) {
  return v_sofar;
  } else {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_binds, v_i), "nm"), v_nm))) {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_binds, v_i), "ty"), ei_str("*")))) {
  return f_ex_vtype((const Value[]){v_nm, v_binds, ei_add(v_i, ei_int(1)), ei_str("*")});
  } else {
  if (ei_truthy(ei_eq(v_sofar, ei_str("")))) {
  return f_ex_vtype((const Value[]){v_nm, v_binds, ei_add(v_i, ei_int(1)), ei_field(ei_index(v_binds, v_i), "ty")});
  } else {
  if (ei_truthy(ei_eq(v_sofar, ei_field(ei_index(v_binds, v_i), "ty")))) {
  return f_ex_vtype((const Value[]){v_nm, v_binds, ei_add(v_i, ei_int(1)), v_sofar});
  } else {
  return f_ex_vtype((const Value[]){v_nm, v_binds, ei_add(v_i, ei_int(1)), ei_str("*")});
  }
  }
  }
  } else {
  return f_ex_vtype((const Value[]){v_nm, v_binds, ei_add(v_i, ei_int(1)), v_sofar});
  }
  }
  return ei_unit();
}
Value f_ex_has_wild(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_arms, v_i), "pname"), ei_str("_")))) {
  return ei_bool(1);
  } else {
  return f_ex_has_wild((const Value[]){v_arms, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_ex_arm_has(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_v = argv[1];
  Value v_i = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_bool(0);
  } else {
  if (ei_truthy(ei_eq(ei_field(ei_index(v_arms, v_i), "pname"), v_v))) {
  return ei_bool(1);
  } else {
  return f_ex_arm_has((const Value[]){v_arms, v_v, ei_add(v_i, ei_int(1))});
  }
  }
  return ei_unit();
}
Value f_ex_first_missing(const Value *argv) {
  (void)argv;
  Value v_variants = argv[0];
  Value v_i = argv[1];
  Value v_arms = argv[2];
  if (ei_truthy(ei_ge(v_i, ei_len(v_variants)))) {
  return ei_str("");
  } else {
  if (ei_truthy(f_ex_arm_has((const Value[]){v_arms, ei_index(v_variants, v_i), ei_int(0)}))) {
  return f_ex_first_missing((const Value[]){v_variants, ei_add(v_i, ei_int(1)), v_arms});
  } else {
  return ei_index(v_variants, v_i);
  }
  }
  return ei_unit();
}
Value f_ex_match(const Value *argv) {
  (void)argv;
  Value v_scrut = argv[0];
  Value v_arms = argv[1];
  Value v_ln = argv[2];
  Value v_binds = argv[3];
  Value v_tmap = argv[4];
  { Value _m = v_scrut;
  if (strcmp(ei_enum_tag(_m), "VarRef") == 0) {
    Value v_v = ei_payload(_m, 0);
  Value v_t = f_ex_vtype((const Value[]){v_v, v_binds, ei_int(0), ei_str("")});
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(v_t, ei_str(""))) || ei_truthy(ei_eq(v_t, ei_str("*")))))) {
  return ei_str("");
  } else {
  Value v_variants = f_ex_variants((const Value[]){v_t, v_tmap, ei_int(0)});
  if (ei_truthy(ei_bool(ei_truthy(ei_eq(ei_len(v_variants), ei_int(0))) || ei_truthy(f_ex_has_wild((const Value[]){v_arms, ei_int(0)}))))) {
  return ei_str("");
  } else {
  Value v_miss = f_ex_first_missing((const Value[]){v_variants, ei_int(0), v_arms});
  if (ei_truthy(ei_eq(v_miss, ei_str("")))) {
  return ei_str("");
  } else {
  return ei_add(ei_add(ei_add(ei_add(ei_add(ei_add(ei_str("line "), f_int_to_str((const Value[]){v_ln})), ei_str(": non-exhaustive match on '")), v_t), ei_str("' — no arm for '")), v_miss), ei_str("' (add it, or a '_' arm)"));
  }
  }
  }
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_ex_arms_walk(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_binds = argv[2];
  Value v_tmap = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_arms)))) {
  return ei_str("");
  } else {
  Value v_x = f_ex_stmts((const Value[]){ei_field(ei_index(v_arms, v_i), "body"), ei_int(0), v_binds, v_tmap});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_ex_arms_walk((const Value[]){v_arms, ei_add(v_i, ei_int(1)), v_binds, v_tmap});
  }
  }
  return ei_unit();
}
Value f_ex_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_binds = argv[1];
  Value v_tmap = argv[2];
  { Value _m = v_nd;
  if (strcmp(ei_enum_tag(_m), "Match") == 0) {
    Value v_scrut = ei_payload(_m, 0);
    Value v_arms = ei_payload(_m, 1);
    Value v_ln = ei_payload(_m, 2);
  Value v_m = f_ex_match((const Value[]){v_scrut, v_arms, v_ln, v_binds, v_tmap});
  if (ei_truthy(ei_ne(v_m, ei_str("")))) {
  return v_m;
  } else {
  return f_ex_arms_walk((const Value[]){v_arms, ei_int(0), v_binds, v_tmap});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "If") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_tb = ei_payload(_m, 1);
    Value v_eb = ei_payload(_m, 2);
  Value v_x = f_ex_stmts((const Value[]){v_tb, ei_int(0), v_binds, v_tmap});
  if (ei_truthy(ei_ne(v_x, ei_str("")))) {
  return v_x;
  } else {
  return f_ex_stmts((const Value[]){v_eb, ei_int(0), v_binds, v_tmap});
  }
  }
  else if (strcmp(ei_enum_tag(_m), "While") == 0) {
    Value v_c = ei_payload(_m, 0);
    Value v_wb = ei_payload(_m, 1);
  return f_ex_stmts((const Value[]){v_wb, ei_int(0), v_binds, v_tmap});
  }
  else if (strcmp(ei_enum_tag(_m), "Quar") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_ex_stmts((const Value[]){v_bd, ei_int(0), v_binds, v_tmap});
  }
  else if (strcmp(ei_enum_tag(_m), "Priv") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_ex_stmts((const Value[]){v_bd, ei_int(0), v_binds, v_tmap});
  }
  else if (strcmp(ei_enum_tag(_m), "Commit") == 0) {
    Value v_bd = ei_payload(_m, 0);
  return f_ex_stmts((const Value[]){v_bd, ei_int(0), v_binds, v_tmap});
  }
  else if (strcmp(ei_enum_tag(_m), "Using") == 0) {
    Value v_caps = ei_payload(_m, 0);
    Value v_bd = ei_payload(_m, 1);
  return f_ex_stmts((const Value[]){v_bd, ei_int(0), v_binds, v_tmap});
  }
  else if (strcmp(ei_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = ei_payload(_m, 0);
    Value v_ps = ei_payload(_m, 1);
    Value v_fbody = ei_payload(_m, 2);
  return f_ex_scope((const Value[]){v_fbody, v_tmap});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_ex_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_binds = argv[2];
  Value v_tmap = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_body)))) {
  return ei_str("");
  } else {
  Value v_here = f_ex_stmt((const Value[]){ei_index(v_body, v_i), v_binds, v_tmap});
  if (ei_truthy(ei_ne(v_here, ei_str("")))) {
  return v_here;
  } else {
  return f_ex_stmts((const Value[]){v_body, ei_add(v_i, ei_int(1)), v_binds, v_tmap});
  }
  }
  return ei_unit();
}
Value f_ex_scope(const Value *argv) {
  (void)argv;
  Value v_fbody = argv[0];
  Value v_tmap = argv[1];
  return f_ex_stmts((const Value[]){v_fbody, ei_int(0), f_ex_binds((const Value[]){v_fbody, ei_int(0), ei_list(0, 0)}), v_tmap});
  return ei_unit();
}
Value f_exhaustive(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(ei_enum_tag(_m), "Prog") == 0) {
    Value v_ss = ei_payload(_m, 0);
  return f_ex_scope((const Value[]){v_ss, f_ex_typemap((const Value[]){v_ss, ei_int(0), ei_list(0, 0)})});
  }
  else {
  return ei_str("");
  }
  }
  return ei_unit();
}
Value f_pg_punct(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_c, ei_str("("))) || ei_truthy(ei_eq(v_c, ei_str(")"))))) || ei_truthy(ei_eq(v_c, ei_str("{"))))) || ei_truthy(ei_eq(v_c, ei_str("}"))))) || ei_truthy(ei_eq(v_c, ei_str("["))))) || ei_truthy(ei_eq(v_c, ei_str("]"))))) || ei_truthy(ei_eq(v_c, ei_str(","))))) || ei_truthy(ei_eq(v_c, ei_str(":"))))) || ei_truthy(ei_eq(v_c, ei_str("."))))) || ei_truthy(ei_eq(v_c, ei_str("|"))))) || ei_truthy(ei_eq(v_c, ei_str("="))))) || ei_truthy(ei_eq(v_c, ei_str("<"))))) || ei_truthy(ei_eq(v_c, ei_str(">"))))) || ei_truthy(ei_eq(v_c, ei_str("+"))))) || ei_truthy(ei_eq(v_c, ei_str("-"))))) || ei_truthy(ei_eq(v_c, ei_str("*"))))) || ei_truthy(ei_eq(v_c, ei_str("/"))))) || ei_truthy(ei_eq(v_c, ei_str("!"))));
  return ei_unit();
}
Value f_pg_str(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  if (ei_truthy(ei_ge(v_i, ei_len(v_s)))) {
  return ei_sub(ei_int(0), ei_int(1));
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (ei_truthy(ei_eq(v_c, ei_str("\"")))) {
  return ei_add(v_i, ei_int(1));
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\\")))) {
  return f_pg_str((const Value[]){v_s, ei_add(v_i, ei_int(2))});
  } else {
  return f_pg_str((const Value[]){v_s, ei_add(v_i, ei_int(1))});
  }
  }
  }
  return ei_unit();
}
Value f_pg_count_nl(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_e = argv[2];
  Value v_n = argv[3];
  if (ei_truthy(ei_ge(v_i, v_e))) {
  return v_n;
  } else {
  if (ei_truthy(ei_eq(f_char_at((const Value[]){v_s, v_i}), ei_str("\n")))) {
  return f_pg_count_nl((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_e, ei_add(v_n, ei_int(1))});
  } else {
  return f_pg_count_nl((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_e, v_n});
  }
  }
  return ei_unit();
}
Value f_pg_at(const Value *argv) {
  (void)argv;
  Value v_ln = argv[0];
  Value v_msg = argv[1];
  return ei_add(ei_add(ei_add(ei_str("line "), f_int_to_str((const Value[]){v_ln})), ei_str(": ")), v_msg);
  return ei_unit();
}
Value f_pg_scan(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_cb = argv[2];
  Value v_cp = argv[3];
  Value v_cs = argv[4];
  Value v_ln = argv[5];
  if (ei_truthy(ei_ge(v_i, ei_len(v_s)))) {
  if (ei_truthy(ei_gt(v_cb, ei_int(0)))) {
  return ei_str("unclosed '{'");
  } else {
  if (ei_truthy(ei_gt(v_cp, ei_int(0)))) {
  return ei_str("unclosed '('");
  } else {
  if (ei_truthy(ei_gt(v_cs, ei_int(0)))) {
  return ei_str("unclosed '['");
  } else {
  return ei_str("");
  }
  }
  }
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (ei_truthy(ei_eq(v_c, ei_str("\n")))) {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, v_cp, v_cs, ei_add(v_ln, ei_int(1))});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("#")))) {
  return f_pg_scan((const Value[]){v_s, f_scan_while((const Value[]){v_s, v_i, ei_fn("is_not_newline", (void*)f_is_not_newline)}), v_cb, v_cp, v_cs, v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\"")))) {
  Value v_e = f_pg_str((const Value[]){v_s, ei_add(v_i, ei_int(1))});
  if (ei_truthy(ei_lt(v_e, ei_int(0)))) {
  return f_pg_at((const Value[]){v_ln, ei_str("unterminated string literal")});
  } else {
  return f_pg_scan((const Value[]){v_s, v_e, v_cb, v_cp, v_cs, f_pg_count_nl((const Value[]){v_s, v_i, v_e, v_ln})});
  }
  } else {
  if (ei_truthy(ei_bool(ei_truthy(f_is_alnum((const Value[]){v_c})) || ei_truthy(f_is_space((const Value[]){v_c}))))) {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, v_cp, v_cs, v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("{")))) {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_add(v_cb, ei_int(1)), v_cp, v_cs, v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("}")))) {
  if (ei_truthy(ei_eq(v_cb, ei_int(0)))) {
  return f_pg_at((const Value[]){v_ln, ei_str("unmatched '}'")});
  } else {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), ei_sub(v_cb, ei_int(1)), v_cp, v_cs, v_ln});
  }
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("(")))) {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, ei_add(v_cp, ei_int(1)), v_cs, v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str(")")))) {
  if (ei_truthy(ei_eq(v_cp, ei_int(0)))) {
  return f_pg_at((const Value[]){v_ln, ei_str("unmatched ')'")});
  } else {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, ei_sub(v_cp, ei_int(1)), v_cs, v_ln});
  }
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("[")))) {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, v_cp, ei_add(v_cs, ei_int(1)), v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("]")))) {
  if (ei_truthy(ei_eq(v_cs, ei_int(0)))) {
  return f_pg_at((const Value[]){v_ln, ei_str("unmatched ']'")});
  } else {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, v_cp, ei_sub(v_cs, ei_int(1)), v_ln});
  }
  } else {
  if (ei_truthy(f_pg_punct((const Value[]){v_c}))) {
  return f_pg_scan((const Value[]){v_s, ei_add(v_i, ei_int(1)), v_cb, v_cp, v_cs, v_ln});
  } else {
  return f_pg_at((const Value[]){v_ln, ei_add(ei_add(ei_str("unexpected character '"), v_c), ei_str("'"))});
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
Value f_parse_gate(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return f_pg_scan((const Value[]){v_s, ei_int(0), ei_int(0), ei_int(0), ei_int(0), ei_int(1)});
  return ei_unit();
}
Value f_wf_line(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_ln = argv[3];
  if (ei_truthy(ei_ge(v_i, ei_len(v_src)))) {
  return ei_int(0);
  } else {
  Value v_c = f_char_at((const Value[]){v_src, v_i});
  if (ei_truthy(ei_eq(v_c, ei_str("\n")))) {
  return f_wf_line((const Value[]){v_src, v_nm, ei_add(v_i, ei_int(1)), ei_add(v_ln, ei_int(1))});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("#")))) {
  return f_wf_line((const Value[]){v_src, v_nm, f_scan_while((const Value[]){v_src, v_i, ei_fn("is_not_newline", (void*)f_is_not_newline)}), v_ln});
  } else {
  if (ei_truthy(ei_eq(v_c, ei_str("\"")))) {
  Value v_e = f_pg_str((const Value[]){v_src, ei_add(v_i, ei_int(1))});
  if (ei_truthy(ei_lt(v_e, ei_int(0)))) {
  return ei_int(0);
  } else {
  return f_wf_line((const Value[]){v_src, v_nm, v_e, f_pg_count_nl((const Value[]){v_src, v_i, v_e, v_ln})});
  }
  } else {
  if (ei_truthy(f_is_alpha((const Value[]){v_c}))) {
  Value v_e = f_scan_while((const Value[]){v_src, v_i, ei_fn("is_alnum", (void*)f_is_alnum)});
  if (ei_truthy(ei_eq(ei_substring(v_src, v_i, v_e), v_nm))) {
  return v_ln;
  } else {
  return f_wf_line((const Value[]){v_src, v_nm, v_e, v_ln});
  }
  } else {
  if (ei_truthy(f_is_digit((const Value[]){v_c}))) {
  return f_wf_line((const Value[]){v_src, v_nm, f_scan_while((const Value[]){v_src, v_i, ei_fn("is_digit", (void*)f_is_digit)}), v_ln});
  } else {
  return f_wf_line((const Value[]){v_src, v_nm, ei_add(v_i, ei_int(1)), v_ln});
  }
  }
  }
  }
  }
  }
  return ei_unit();
}
Value f_wf_qname(const Value *argv) {
  (void)argv;
  Value v_msg = argv[0];
  Value v_prefix = argv[1];
  Value v_rest = ei_substring(v_msg, ei_len(v_prefix), ei_len(v_msg));
  return ei_substring(v_rest, ei_int(0), ei_index_of(v_rest, ei_str("'")));
  return ei_unit();
}
Value f_wf_with_line(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  Value v_nm = argv[1];
  Value v_msg = argv[2];
  Value v_ln = f_wf_line((const Value[]){v_src, v_nm, ei_int(0), ei_int(1)});
  if (ei_truthy(ei_eq(v_ln, ei_int(0)))) {
  return v_msg;
  } else {
  return ei_add(ei_add(ei_add(ei_str("line "), f_int_to_str((const Value[]){v_ln})), ei_str(": ")), v_msg);
  }
  return ei_unit();
}
Value f_wf_locate(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  Value v_msg = argv[1];
  if (ei_truthy(ei_starts_with(v_msg, ei_str("undefined name '")))) {
  return f_wf_with_line((const Value[]){v_src, f_wf_qname((const Value[]){v_msg, ei_str("undefined name '")}), v_msg});
  } else {
  if (ei_truthy(ei_starts_with(v_msg, ei_str("call to undefined function '")))) {
  return f_wf_with_line((const Value[]){v_src, f_wf_qname((const Value[]){v_msg, ei_str("call to undefined function '")}), v_msg});
  } else {
  return v_msg;
  }
  }
  return ei_unit();
}
static void _ei_top(void) {
  Value v_src = ei_loadSource(ei_str("input.eide"));
  Value v_pe = f_parse_gate((const Value[]){v_src});
  if (ei_truthy(ei_ne(v_pe, ei_str("")))) {
  { Value _args[] = { ei_add(ei_str("PARSE ERROR: "), v_pe) };
    ei_effect("emit", 1, _args); }
  } else {
  Value v_tree = ei_enumv("Prog", (Value[]){f_resolve_all((const Value[]){v_src})}, 1);
  Value v_wf = f_wellformed((const Value[]){v_tree});
  if (ei_truthy(ei_ne(v_wf, ei_str("")))) {
  { Value _args[] = { ei_add(ei_str("ILL-FORMED: "), f_wf_locate((const Value[]){v_src, v_wf})) };
    ei_effect("emit", 1, _args); }
  } else {
  Value v_ty = f_typecheck((const Value[]){v_tree});
  if (ei_truthy(ei_ne(v_ty, ei_str("")))) {
  { Value _args[] = { ei_add(ei_str("ILL-FORMED: "), f_wf_locate((const Value[]){v_src, v_ty})) };
    ei_effect("emit", 1, _args); }
  } else {
  Value v_ex = f_exhaustive((const Value[]){v_tree});
  if (ei_truthy(ei_ne(v_ex, ei_str("")))) {
  { Value _args[] = { ei_add(ei_str("ILL-FORMED: "), f_wf_locate((const Value[]){v_src, v_ex})) };
    ei_effect("emit", 1, _args); }
  } else {
  Value v_result = f_check_program((const Value[]){v_tree});
  Value v_cbad = f_cost_check((const Value[]){v_tree});
  Value v_confbad = f_conf_check((const Value[]){v_tree});
  { Value _m = v_result;
  if (strcmp(ei_enum_tag(_m), "St") == 0) {
    Value v_t = ei_payload(_m, 0);
    Value v_c = ei_payload(_m, 1);
    Value v_f = ei_payload(_m, 2);
    Value v_r = ei_payload(_m, 3);
    Value v_b = ei_payload(_m, 4);
    Value v_bl = ei_payload(_m, 5);
  if (ei_truthy(ei_bool(ei_truthy(ei_bool(ei_truthy(ei_eq(v_b, ei_int(0))) && ei_truthy(ei_eq(v_cbad, ei_int(0))))) && ei_truthy(ei_eq(v_confbad, ei_int(0)))))) {
  { Value _args[] = { ei_str("SAFE") };
    ei_effect("emit", 1, _args); }
  } else {
  if (ei_truthy(ei_bool(ei_truthy(ei_gt(v_b, ei_int(0))) && ei_truthy(ei_ne(v_bl, ei_int(0)))))) {
  { Value _args[] = { ei_add(ei_add(ei_str("UNSAFE: line "), f_int_to_str((const Value[]){v_bl})), ei_str(": tainted data reaches a sink or drives control flow — route it through extract<ClosedType> in a quarantined block first")) };
    ei_effect("emit", 1, _args); }
  } else {
  { Value _args[] = { ei_str("UNSAFE") };
    ei_effect("emit", 1, _args); }
  }
  }
  }
  }
  }
  }
  }
  }
}
int main(void) {
  ei_trace_start();
  ei_run_big_stack(_ei_top);
  ei_trace_end();
  return 0;
}
