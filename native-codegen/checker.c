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
Value f_is_effect_mods(const Value *argv) {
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
  if (on_truthy(f_is_effect_mods((const Value[]){on_index(v_mods, v_j)}))) {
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
Value f_add_inputs(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_names)))) {
  return v_acc;
  } else {
  if (on_truthy(f_includes((const Value[]){on_index(v_mods, v_j), on_str("input")}))) {
  return f_add_inputs((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), on_append(v_acc, on_index(v_names, v_j))});
  } else {
  return f_add_inputs((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_collect_inputs(const Value *argv) {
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
  return f_collect_inputs((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_inputs((const Value[]){v_names, v_mods, on_int(0), v_acc})});
  }
  else {
  return f_collect_inputs((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_is_priv_class(const Value *argv) {
  (void)argv;
  Value v_ctx = argv[0];
  return on_bool(on_truthy(on_eq(v_ctx, on_str("priv"))) || on_truthy(on_eq(v_ctx, on_str("commit"))));
  return on_unit();
}
Value f_is_sink(const Value *argv) {
  (void)argv;
  Value v_name = argv[0];
  Value v_env = argv[1];
  return f_includes((const Value[]){on_field(v_env, "sinks"), v_name});
  return on_unit();
}
Value f_is_irrev(const Value *argv) {
  (void)argv;
  Value v_name = argv[0];
  Value v_env = argv[1];
  return f_includes((const Value[]){on_field(v_env, "irrev"), v_name});
  return on_unit();
}
Value f_add_irrev(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_names)))) {
  return v_acc;
  } else {
  if (on_truthy(f_includes((const Value[]){on_index(v_mods, v_j), on_str("irreversible")}))) {
  return f_add_irrev((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), on_append(v_acc, on_index(v_names, v_j))});
  } else {
  return f_add_irrev((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_collect_irrev(const Value *argv) {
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
  return f_collect_irrev((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_irrev((const Value[]){v_names, v_mods, on_int(0), v_acc})});
  }
  else {
  return f_collect_irrev((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_mods_kind(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_mods)))) {
  return on_str("effect");
  } else {
  if (on_truthy(on_eq(on_index(v_mods, v_i), on_str(":kind")))) {
  return on_index(v_mods, on_add(v_i, on_int(1)));
  } else {
  return f_mods_kind((const Value[]){v_mods, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_add_kinds(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_names)))) {
  return v_acc;
  } else {
  if (on_truthy(f_is_effect_mods((const Value[]){on_index(v_mods, v_j)}))) {
  return f_add_kinds((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), on_append(v_acc, f_mods_kind((const Value[]){on_index(v_mods, v_j), on_int(0)}))});
  } else {
  return f_add_kinds((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_collect_kinds(const Value *argv) {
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
  return f_collect_kinds((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_kinds((const Value[]){v_names, v_mods, on_int(0), v_acc})});
  }
  else {
  return f_collect_kinds((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_find_allow(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_list(0, 0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return v_kinds;
  }
  else {
  return f_find_allow((const Value[]){v_ss, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_has_allow(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_bool(0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_bool(1);
  }
  else {
  return f_has_allow((const Value[]){v_ss, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_kind_bad(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_env = argv[1];
  if (on_truthy(on_field(v_env, "haspolicy"))) {
  Value v_ki = f_find_index((const Value[]){on_field(v_env, "sinks"), v_nm});
  if (on_truthy(on_ge(v_ki, on_int(0)))) {
  if (on_truthy(f_includes((const Value[]){on_field(v_env, "allowed"), on_index(on_field(v_env, "kinds"), v_ki)}))) {
  return on_int(0);
  } else {
  return on_int(1);
  }
  } else {
  return on_int(0);
  }
  } else {
  return on_int(0);
  }
  return on_unit();
}
Value f_intersect(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_a)))) {
  return v_acc;
  } else {
  if (on_truthy(f_includes((const Value[]){v_b, on_index(v_a, v_i)}))) {
  return f_intersect((const Value[]){v_a, v_b, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_a, v_i))});
  } else {
  return f_intersect((const Value[]){v_a, v_b, on_add(v_i, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_caps_bad(const Value *argv) {
  (void)argv;
  Value v_caps = argv[0];
  Value v_i = argv[1];
  Value v_env = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_caps)))) {
  return on_int(0);
  } else {
  return on_add(f_b2i((const Value[]){on_eq(f_includes((const Value[]){on_field(v_env, "sinks"), on_index(v_caps, v_i)}), on_bool(0))}), f_caps_bad((const Value[]){v_caps, on_add(v_i, on_int(1)), v_env}));
  }
  return on_unit();
}
Value f_b2i(const Value *argv) {
  (void)argv;
  Value v_x = argv[0];
  if (on_truthy(v_x)) {
  return on_int(1);
  } else {
  return on_int(0);
  }
  return on_unit();
}
Value f_without(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  if (on_truthy(on_eq(on_index(v_xs, v_i), v_nm))) {
  return f_without((const Value[]){v_xs, v_nm, on_add(v_i, on_int(1)), v_acc});
  } else {
  return f_without((const Value[]){v_xs, v_nm, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, v_i))});
  }
  }
  return on_unit();
}
Value f_without_prefix(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_prefix = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  if (on_truthy(on_starts_with(on_index(v_xs, v_i), v_prefix))) {
  return f_without_prefix((const Value[]){v_xs, v_prefix, on_add(v_i, on_int(1)), v_acc});
  } else {
  return f_without_prefix((const Value[]){v_xs, v_prefix, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, v_i))});
  }
  }
  return on_unit();
}
Value f_taint_of(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_ft = argv[2];
  Value v_rt = argv[3];
  Value v_smap = argv[4];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return on_bool(1);
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return f_includes((const Value[]){v_tnt, v_nm});
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  if (on_truthy(f_includes((const Value[]){on_field(v_smap, "fvars"), v_nm}))) {
  return on_bool(1);
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_smap, "inputs"), v_nm}))) {
  return on_bool(1);
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_smap, "aret"), v_nm}))) {
  return on_bool(1);
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_smap, "names"), v_nm}))) {
  return f_call_flows_tainted((const Value[]){v_ar, v_nm, on_int(0), v_tnt, v_ft, v_rt, v_smap});
  } else {
  return f_taint_any((const Value[]){v_ar, v_tnt, v_ft, v_rt, v_smap, on_int(0)});
  }
  }
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_bool(on_truthy(f_taint_of((const Value[]){v_l, v_tnt, v_ft, v_rt, v_smap})) || on_truthy(f_taint_of((const Value[]){v_r, v_tnt, v_ft, v_rt, v_smap})));
  }
  else if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e2 = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_taint_any((const Value[]){v_fvals, v_tnt, v_ft, v_rt, v_smap, on_int(0)});
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  Value v_rn = f_var_name((const Value[]){v_rec});
  if (on_truthy(on_bool(on_truthy(on_ne(v_rn, on_str(""))) && on_truthy(f_includes((const Value[]){v_rt, v_rn}))))) {
  return f_includes((const Value[]){v_ft, on_add(on_add(v_rn, on_str("#")), v_fname)});
  } else {
  return f_taint_of((const Value[]){v_rec, v_tnt, v_ft, v_rt, v_smap});
  }
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_taint_any((const Value[]){v_elems, v_tnt, v_ft, v_rt, v_smap, on_int(0)});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_bool(on_truthy(f_taint_any((const Value[]){v_kexprs, v_tnt, v_ft, v_rt, v_smap, on_int(0)})) || on_truthy(f_taint_any((const Value[]){v_vexprs, v_tnt, v_ft, v_rt, v_smap, on_int(0)})));
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_bool(on_truthy(f_taint_of((const Value[]){v_cont, v_tnt, v_ft, v_rt, v_smap})) || on_truthy(f_taint_of((const Value[]){v_idx, v_tnt, v_ft, v_rt, v_smap})));
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_taint_any(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_tnt = argv[1];
  Value v_ft = argv[2];
  Value v_rt = argv[3];
  Value v_smap = argv[4];
  Value v_i = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_bool(0);
  } else {
  if (on_truthy(f_taint_of((const Value[]){on_index(v_ar, v_i), v_tnt, v_ft, v_rt, v_smap}))) {
  return on_bool(1);
  } else {
  return f_taint_any((const Value[]){v_ar, v_tnt, v_ft, v_rt, v_smap, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_bool(0);
  } else {
  if (on_truthy(on_bool(on_truthy(f_includes((const Value[]){on_field(v_smap, "flowset"), on_add(on_add(v_nm, on_str("#")), v_i)})) && on_truthy(f_taint_of((const Value[]){on_index(v_ar, v_i), v_tnt, v_ft, v_rt, v_smap}))))) {
  return on_bool(1);
  } else {
  return f_call_flows_tainted((const Value[]){v_ar, v_nm, on_add(v_i, on_int(1)), v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return on_unit();
}
Value f_is_straight(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_bool(1);
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_is_straight((const Value[]){v_body, on_add(v_i, on_int(1))});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_is_straight((const Value[]){v_body, on_add(v_i, on_int(1))});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_is_straight((const Value[]){v_body, on_add(v_i, on_int(1))});
  }
  else {
  return on_bool(0);
  }
  }
  }
  return on_unit();
}
Value f_straight_ret(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_bool(0);
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return on_bool(on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es})) || on_truthy(f_straight_ret((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es})));
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)});
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es}))) {
  return f_straight_ret((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_cl, v_nm), v_es});
  } else {
  return f_straight_ret((const Value[]){v_body, on_add(v_i, on_int(1)), v_cl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)});
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es}))) {
  return f_straight_ret((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_cl, v_nm), v_es});
  } else {
  return f_straight_ret((const Value[]){v_body, on_add(v_i, on_int(1)), v_cl, v_es});
  }
  }
  else {
  return f_straight_ret((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  }
  return on_unit();
}
Value f_flow_params(const Value *argv) {
  (void)argv;
  Value v_params = argv[0];
  Value v_body = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  Value v_es = argv[4];
  if (on_truthy(on_ge(v_j, on_len(v_params)))) {
  return v_acc;
  } else {
  if (on_truthy(f_straight_ret((const Value[]){v_body, on_int(0), on_list((Value[]){on_index(v_params, v_j)}, 1), v_es}))) {
  return f_flow_params((const Value[]){v_params, v_body, on_add(v_j, on_int(1)), on_append(v_acc, on_index(v_params, v_j)), v_es});
  } else {
  return f_flow_params((const Value[]){v_params, v_body, on_add(v_j, on_int(1)), v_acc, v_es});
  }
  }
  return on_unit();
}
Value f_add_flowset(const Value *argv) {
  (void)argv;
  Value v_fn2 = argv[0];
  Value v_params = argv[1];
  Value v_flows = argv[2];
  Value v_p = argv[3];
  Value v_acc = argv[4];
  if (on_truthy(on_ge(v_p, on_len(v_params)))) {
  return v_acc;
  } else {
  if (on_truthy(f_includes((const Value[]){v_flows, on_index(v_params, v_p)}))) {
  return f_add_flowset((const Value[]){v_fn2, v_params, v_flows, on_add(v_p, on_int(1)), on_append(v_acc, on_add(on_add(v_fn2, on_str("#")), v_p))});
  } else {
  return f_add_flowset((const Value[]){v_fn2, v_params, v_flows, on_add(v_p, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_build_flowset(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_es = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  if (on_truthy(f_is_straight((const Value[]){v_body, on_int(0)}))) {
  return f_build_flowset((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_flowset((const Value[]){v_fname, v_ps, f_flow_params((const Value[]){v_ps, v_body, on_int(0), on_list(0, 0), v_es}), on_int(0), v_acc}), v_es});
  } else {
  return f_build_flowset((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_flowset((const Value[]){v_fname, v_ps, v_ps, on_int(0), v_acc}), v_es});
  }
  }
  else {
  return f_build_flowset((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_es});
  }
  }
  }
  return on_unit();
}
Value f_pos_leaks(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_p = argv[2];
  Value v_tnt = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(on_ge(v_p, on_len(v_ar)))) {
  return on_bool(0);
  } else {
  if (on_truthy(on_bool(on_truthy(f_includes((const Value[]){v_pl, on_add(on_add(v_nm, on_str("#")), v_p)})) && on_truthy(f_taint_of((const Value[]){on_index(v_ar, v_p), v_tnt, on_list(0, 0), on_list(0, 0), v_es}))))) {
  return on_bool(1);
  } else {
  return f_pos_leaks((const Value[]){v_nm, v_ar, on_add(v_p, on_int(1)), v_tnt, v_pl, v_es});
  }
  }
  return on_unit();
}
Value f_call_leaks(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(f_includes((const Value[]){v_sinks, v_nm}))) {
  if (on_truthy(f_taint_any((const Value[]){v_ar, v_tnt, on_list(0, 0), on_list(0, 0), v_es, on_int(0)}))) {
  return on_bool(1);
  } else {
  return f_args_leak((const Value[]){v_ar, on_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  } else {
  if (on_truthy(f_pos_leaks((const Value[]){v_nm, v_ar, on_int(0), v_tnt, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_args_leak((const Value[]){v_ar, on_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  return on_unit();
}
Value f_args_leak(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_p = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(on_ge(v_p, on_len(v_ar)))) {
  return on_bool(0);
  } else {
  return on_bool(on_truthy(f_expr_leaks((const Value[]){on_index(v_ar, v_p), v_tnt, v_sinks, v_pl, v_es})) || on_truthy(f_args_leak((const Value[]){v_ar, on_add(v_p, on_int(1)), v_tnt, v_sinks, v_pl, v_es})));
  }
  return on_unit();
}
Value f_expr_leaks(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_sinks = argv[2];
  Value v_pl = argv[3];
  Value v_es = argv[4];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_call_leaks((const Value[]){v_nm, v_ar, v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_bool(on_truthy(f_expr_leaks((const Value[]){v_l, v_tnt, v_sinks, v_pl, v_es})) || on_truthy(f_expr_leaks((const Value[]){v_r, v_tnt, v_sinks, v_pl, v_es})));
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_expr_leaks((const Value[]){v_inner, v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_args_leak((const Value[]){v_fvals, on_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_args_leak((const Value[]){v_elems, on_int(0), v_tnt, v_sinks, v_pl, v_es});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_bool(on_truthy(f_args_leak((const Value[]){v_kexprs, on_int(0), v_tnt, v_sinks, v_pl, v_es})) || on_truthy(f_args_leak((const Value[]){v_vexprs, on_int(0), v_tnt, v_sinks, v_pl, v_es})));
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_bool(on_truthy(f_expr_leaks((const Value[]){v_cont, v_tnt, v_sinks, v_pl, v_es})) || on_truthy(f_expr_leaks((const Value[]){v_idx, v_tnt, v_sinks, v_pl, v_es})));
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_expr_leaks((const Value[]){v_rec, v_tnt, v_sinks, v_pl, v_es});
  }
  else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_leak_bind(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_e = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es}))) {
  return on_append(f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)}), v_nm);
  } else {
  return f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)});
  }
  return on_unit();
}
Value f_arms_leak(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_bool(0);
  } else {
  return on_bool(on_truthy(f_leak_body((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_tnt, v_sinks, v_pl, v_es})) || on_truthy(f_arms_leak((const Value[]){v_arms, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es})));
  }
  return on_unit();
}
Value f_leak_body(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_bool(0);
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  if (on_truthy(f_expr_leaks((const Value[]){v_e, v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), f_leak_bind((const Value[]){v_nm, v_e, v_tnt, v_es}), v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  if (on_truthy(f_expr_leaks((const Value[]){v_e, v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), f_leak_bind((const Value[]){v_nm, v_e, v_tnt, v_es}), v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  if (on_truthy(f_call_leaks((const Value[]){v_nm, v_ar, v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  if (on_truthy(f_expr_leaks((const Value[]){v_e, v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  if (on_truthy(on_bool(on_truthy(f_leak_body((const Value[]){v_tb, on_int(0), v_tnt, v_sinks, v_pl, v_es})) || on_truthy(f_leak_body((const Value[]){v_eb, on_int(0), v_tnt, v_sinks, v_pl, v_es}))))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  if (on_truthy(f_leak_body((const Value[]){v_wb, on_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  if (on_truthy(f_leak_body((const Value[]){v_bd, on_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  if (on_truthy(f_leak_body((const Value[]){v_bd, on_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  if (on_truthy(f_leak_body((const Value[]){v_bd, on_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  if (on_truthy(f_leak_body((const Value[]){v_bd, on_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  if (on_truthy(f_arms_leak((const Value[]){v_arms, on_int(0), v_tnt, v_sinks, v_pl, v_es}))) {
  return on_bool(1);
  } else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  else {
  return f_leak_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_sinks, v_pl, v_es});
  }
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_j, on_len(v_ps)))) {
  return v_acc;
  } else {
  if (on_truthy(f_leak_body((const Value[]){v_body, on_int(0), on_list((Value[]){on_index(v_ps, v_j)}, 1), v_sinks, v_pl, v_es}))) {
  return f_leak_params((const Value[]){v_fname, v_ps, v_body, on_add(v_j, on_int(1)), on_append(v_acc, on_add(on_add(v_fname, on_str("#")), v_j)), v_sinks, v_pl, v_es});
  } else {
  return f_leak_params((const Value[]){v_fname, v_ps, v_body, on_add(v_j, on_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  return on_unit();
}
Value f_build_leakset(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return f_build_leakset((const Value[]){v_ss, on_add(v_i, on_int(1)), f_leak_params((const Value[]){v_fname, v_ps, v_body, on_int(0), v_acc, v_sinks, v_pl, v_es}), v_sinks, v_pl, v_es});
  }
  else {
  return f_build_leakset((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  }
  return on_unit();
}
Value f_build_leakset_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_prev = argv[1];
  Value v_sinks = argv[2];
  Value v_es = argv[3];
  Value v_next = f_build_leakset((const Value[]){v_ss, on_int(0), on_list(0, 0), v_sinks, v_prev, v_es});
  if (on_truthy(on_eq(on_len(v_next), on_len(v_prev)))) {
  return v_next;
  } else {
  return f_build_leakset_fix((const Value[]){v_ss, v_next, v_sinks, v_es});
  }
  return on_unit();
}
Value f_build_aleak(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_sinks = argv[3];
  Value v_pl = argv[4];
  Value v_es = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  if (on_truthy(f_leak_body((const Value[]){v_body, on_int(0), on_list(0, 0), v_sinks, v_pl, v_es}))) {
  return f_build_aleak((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, v_fname), v_sinks, v_pl, v_es});
  } else {
  return f_build_aleak((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  else {
  return f_build_aleak((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_sinks, v_pl, v_es});
  }
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_p, on_len(v_ar)))) {
  return on_int(0);
  } else {
  if (on_truthy(on_bool(on_truthy(f_includes((const Value[]){on_field(v_smap, "leakset"), on_add(on_add(v_nm, on_str("#")), v_p)})) && on_truthy(f_taint_of((const Value[]){on_index(v_ar, v_p), v_tnt, v_ft, v_rt, v_smap}))))) {
  return on_add(on_int(1), f_leak_pos_bad((const Value[]){v_nm, v_ar, on_add(v_p, on_int(1)), v_tnt, v_ft, v_rt, v_smap}));
  } else {
  return f_leak_pos_bad((const Value[]){v_nm, v_ar, on_add(v_p, on_int(1)), v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return on_unit();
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
  if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  Value v_base = on_add(on_add(on_add(f_leak_pos_bad((const Value[]){v_nm, v_ar, on_int(0), v_tnt, v_ft, v_rt, on_field(v_env, "smap")}), f_b2i((const Value[]){f_includes((const Value[]){on_field(on_field(v_env, "smap"), "aleak"), v_nm})})), f_b2i((const Value[]){f_includes((const Value[]){on_field(on_field(v_env, "smap"), "fvars"), v_nm})})), f_leak_bad_list((const Value[]){v_ar, on_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  if (on_truthy(f_includes((const Value[]){on_field(on_field(v_env, "smap"), "names"), v_nm}))) {
  return on_add(v_base, f_fnbody_bad((const Value[]){v_nm, v_ar, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  } else {
  return v_base;
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_add(f_leak_bad((const Value[]){v_l, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad((const Value[]){v_r, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_leak_bad((const Value[]){v_inner, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_leak_bad_list((const Value[]){v_fvals, on_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_leak_bad_list((const Value[]){v_elems, on_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_add(f_leak_bad_list((const Value[]){v_kexprs, on_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad_list((const Value[]){v_vexprs, on_int(0), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_add(f_leak_bad((const Value[]){v_cont, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad((const Value[]){v_idx, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_leak_bad((const Value[]){v_rec, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else {
  return on_int(0);
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_int(0);
  } else {
  return on_add(f_leak_bad((const Value[]){on_index(v_xs, v_i), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}), f_leak_bad_list((const Value[]){v_xs, on_add(v_i, on_int(1)), v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  }
  return on_unit();
}
Value f_arms_ret_tainted(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_bool(0);
  } else {
  return on_bool(on_truthy(f_body_ret_tainted((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_tnt, v_es})) || on_truthy(f_arms_ret_tainted((const Value[]){v_arms, on_add(v_i, on_int(1)), v_tnt, v_es})));
  }
  return on_unit();
}
Value f_body_ret_tainted(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_es = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_bool(0);
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)});
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es}))) {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_cl, v_nm), v_es});
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_cl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_cl = f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)});
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, on_list(0, 0), on_list(0, 0), v_es}))) {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_cl, v_nm), v_es});
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_cl, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  if (on_truthy(on_bool(on_truthy(f_body_ret_tainted((const Value[]){v_tb, on_int(0), v_tnt, v_es})) || on_truthy(f_body_ret_tainted((const Value[]){v_eb, on_int(0), v_tnt, v_es}))))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  if (on_truthy(f_body_ret_tainted((const Value[]){v_wb, on_int(0), v_tnt, v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  if (on_truthy(f_arms_ret_tainted((const Value[]){v_arms, on_int(0), v_tnt, v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  if (on_truthy(f_body_ret_tainted((const Value[]){v_bd, on_int(0), v_tnt, v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  if (on_truthy(f_body_ret_tainted((const Value[]){v_bd, on_int(0), v_tnt, v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  if (on_truthy(f_body_ret_tainted((const Value[]){v_bd, on_int(0), v_tnt, v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  if (on_truthy(f_body_ret_tainted((const Value[]){v_bd, on_int(0), v_tnt, v_es}))) {
  return on_bool(1);
  } else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  else {
  return f_body_ret_tainted((const Value[]){v_body, on_add(v_i, on_int(1)), v_tnt, v_es});
  }
  }
  }
  return on_unit();
}
Value f_build_aret(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_es = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  if (on_truthy(f_body_ret_tainted((const Value[]){v_body, on_int(0), on_list(0, 0), v_es}))) {
  return f_build_aret((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, v_fname), v_es});
  } else {
  return f_build_aret((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_es});
  }
  }
  else {
  return f_build_aret((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_es});
  }
  }
  }
  return on_unit();
}
Value f_build_aret_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_prev = argv[1];
  Value v_inputs = argv[2];
  Value v_fvars = argv[3];
  Value v_es = on_rec((const char*[]){"names", "flowset", "inputs", "aret", "fvars"}, (Value[]){on_list(0, 0), on_list(0, 0), v_inputs, v_prev, v_fvars}, 5);
  Value v_next = f_build_aret((const Value[]){v_ss, on_int(0), on_list(0, 0), v_es});
  if (on_truthy(on_eq(on_len(v_next), on_len(v_prev)))) {
  return v_next;
  } else {
  return f_build_aret_fix((const Value[]){v_ss, v_next, v_inputs, v_fvars});
  }
  return on_unit();
}
Value f_is_fnval(const Value *argv) {
  (void)argv;
  Value v_v = argv[0];
  Value v_names = argv[1];
  Value v_cur = argv[2];
  return on_bool(on_truthy(f_includes((const Value[]){v_names, v_v})) || on_truthy(f_includes((const Value[]){v_cur, v_v})));
  return on_unit();
}
Value f_add_uniq(const Value *argv) {
  (void)argv;
  Value v_set = argv[0];
  Value v_x = argv[1];
  if (on_truthy(f_includes((const Value[]){v_set, v_x}))) {
  return v_set;
  } else {
  return on_append(v_set, v_x);
  }
  return on_unit();
}
Value f_arg_fnval(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_names = argv[1];
  Value v_cur = argv[2];
  Value v_v = f_var_name((const Value[]){v_e});
  if (on_truthy(on_eq(v_v, on_str("")))) {
  return on_bool(0);
  } else {
  return f_is_fnval((const Value[]){v_v, v_names, v_cur});
  }
  return on_unit();
}
Value f_prop_params(const Value *argv) {
  (void)argv;
  Value v_ps = argv[0];
  Value v_args = argv[1];
  Value v_i = argv[2];
  Value v_cur = argv[3];
  Value v_names = argv[4];
  if (on_truthy(on_bool(on_truthy(on_ge(v_i, on_len(v_args))) || on_truthy(on_ge(v_i, on_len(v_ps)))))) {
  return v_cur;
  } else {
  if (on_truthy(f_arg_fnval((const Value[]){on_index(v_args, v_i), v_names, v_cur}))) {
  return f_prop_params((const Value[]){v_ps, v_args, on_add(v_i, on_int(1)), f_add_uniq((const Value[]){v_cur, on_index(v_ps, v_i)}), v_names});
  } else {
  return f_prop_params((const Value[]){v_ps, v_args, on_add(v_i, on_int(1)), v_cur, v_names});
  }
  }
  return on_unit();
}
Value f_fvars_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_names = argv[1];
  Value v_cur = argv[2];
  Value v_ss = argv[3];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  if (on_truthy(f_includes((const Value[]){v_names, v_nm}))) {
  return f_fvars_exprs((const Value[]){v_ar, on_int(0), v_names, f_prop_params((const Value[]){f_find_fn_params((const Value[]){v_ss, v_nm, on_int(0)}), v_ar, on_int(0), v_cur, v_names}), v_ss});
  } else {
  return f_fvars_exprs((const Value[]){v_ar, on_int(0), v_names, v_cur, v_ss});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return f_fvars_expr((const Value[]){v_r, v_names, f_fvars_expr((const Value[]){v_l, v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_fvars_expr((const Value[]){v_inner, v_names, v_cur, v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_fvars_exprs((const Value[]){v_fvals, on_int(0), v_names, v_cur, v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_fvars_exprs((const Value[]){v_elems, on_int(0), v_names, v_cur, v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = on_payload(_m, 0);
    Value v_vx = on_payload(_m, 1);
  return f_fvars_exprs((const Value[]){v_vx, on_int(0), v_names, f_fvars_exprs((const Value[]){v_kx, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return f_fvars_expr((const Value[]){v_idx, v_names, f_fvars_expr((const Value[]){v_cont, v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_fvars_expr((const Value[]){v_rec, v_names, v_cur, v_ss});
  }
  else {
  return v_cur;
  }
  }
  return on_unit();
}
Value f_fvars_exprs(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_cur = argv[3];
  Value v_ss = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return v_cur;
  } else {
  return f_fvars_exprs((const Value[]){v_ar, on_add(v_i, on_int(1)), v_names, f_fvars_expr((const Value[]){on_index(v_ar, v_i), v_names, v_cur, v_ss}), v_ss});
  }
  return on_unit();
}
Value f_fvars_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_cur = argv[3];
  Value v_ss = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_cur;
  } else {
  return f_fvars_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  return on_unit();
}
Value f_fvars_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_names = argv[2];
  Value v_cur = argv[3];
  Value v_ss = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return v_cur;
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_c1 = f_fvars_expr((const Value[]){v_e, v_names, v_cur, v_ss});
  if (on_truthy(f_arg_fnval((const Value[]){v_e, v_names, v_c1}))) {
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_add_uniq((const Value[]){v_c1, v_nm}), v_ss});
  } else {
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, v_c1, v_ss});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_c1 = f_fvars_expr((const Value[]){v_e, v_names, v_cur, v_ss});
  if (on_truthy(f_arg_fnval((const Value[]){v_e, v_names, v_c1}))) {
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_add_uniq((const Value[]){v_c1, v_nm}), v_ss});
  } else {
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, v_c1, v_ss});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_expr((const Value[]){on_enumv("Call", (Value[]){v_nm, v_ar}, 2), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_expr((const Value[]){v_e, v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_eb, on_int(0), v_names, f_fvars_stmts((const Value[]){v_tb, on_int(0), v_names, v_cur, v_ss}), v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_wb, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_bd, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_arms((const Value[]){v_arms, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_fbody = on_payload(_m, 2);
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, f_fvars_stmts((const Value[]){v_fbody, on_int(0), v_names, v_cur, v_ss}), v_ss});
  }
  else {
  return f_fvars_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_names, v_cur, v_ss});
  }
  }
  }
  return on_unit();
}
Value f_build_fvars_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_names = argv[1];
  Value v_prev = argv[2];
  Value v_next = f_fvars_stmts((const Value[]){v_ss, on_int(0), v_names, v_prev, v_ss});
  if (on_truthy(on_eq(on_len(v_next), on_len(v_prev)))) {
  return v_next;
  } else {
  return f_build_fvars_fix((const Value[]){v_ss, v_names, v_next});
  }
  return on_unit();
}
Value f_build_smap(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_names = f_collect_fnames((const Value[]){v_ss, on_int(0), on_list(0, 0)});
  Value v_inputs = f_collect_inputs((const Value[]){v_ss, on_int(0), on_list(0, 0)});
  Value v_fvars = f_build_fvars_fix((const Value[]){v_ss, v_names, on_list(0, 0)});
  Value v_aret = f_build_aret_fix((const Value[]){v_ss, on_list(0, 0), v_inputs, v_fvars});
  Value v_es = on_rec((const char*[]){"names", "flowset", "inputs", "aret", "fvars"}, (Value[]){on_list(0, 0), on_list(0, 0), v_inputs, v_aret, v_fvars}, 5);
  Value v_sinks = f_collect_sinks((const Value[]){v_ss, on_int(0), on_list(0, 0)});
  Value v_pl = f_build_leakset_fix((const Value[]){v_ss, on_list(0, 0), v_sinks, v_es});
  return on_rec((const char*[]){"names", "flowset", "leakset", "aleak", "inputs", "aret", "fvars"}, (Value[]){v_names, f_build_flowset((const Value[]){v_ss, on_int(0), on_list(0, 0), v_es}), v_pl, f_build_aleak((const Value[]){v_ss, on_int(0), on_list(0, 0), v_sinks, v_pl, v_es}), v_inputs, v_aret, v_fvars}, 7);
  return on_unit();
}
Value f_is_container_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tntc = argv[1];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return on_bool(1);
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return on_bool(1);
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_bool(1);
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return f_includes((const Value[]){v_tntc, v_nm});
  }
  else if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e2 = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_bool(0);
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_bool(0);
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_i, on_len(v_fnames)))) {
  return v_acc;
  } else {
  if (on_truthy(f_taint_of((const Value[]){on_index(v_fvals, v_i), v_tnt, v_ft, v_rt, v_smap}))) {
  return f_add_fields((const Value[]){v_nm, v_fnames, v_fvals, on_add(v_i, on_int(1)), on_append(v_acc, on_add(on_add(v_nm, on_str("#")), on_index(v_fnames, v_i))), v_tnt, v_ft, v_rt, v_smap});
  } else {
  return f_add_fields((const Value[]){v_nm, v_fnames, v_fvals, on_add(v_i, on_int(1)), v_acc, v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return on_unit();
}
Value f_copy_fields(const Value *argv) {
  (void)argv;
  Value v_ft = argv[0];
  Value v_oldp = argv[1];
  Value v_newp = argv[2];
  Value v_i = argv[3];
  Value v_acc = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_ft)))) {
  return v_acc;
  } else {
  if (on_truthy(on_starts_with(on_index(v_ft, v_i), v_oldp))) {
  Value v_suffix = on_substring(on_index(v_ft, v_i), on_len(v_oldp), on_len(on_index(v_ft, v_i)));
  return f_copy_fields((const Value[]){v_ft, v_oldp, v_newp, on_add(v_i, on_int(1)), on_append(v_acc, on_add(v_newp, v_suffix))});
  } else {
  return f_copy_fields((const Value[]){v_ft, v_oldp, v_newp, on_add(v_i, on_int(1)), v_acc});
  }
  }
  return on_unit();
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
  Value v_cleared = f_without((const Value[]){v_tnt, v_nm, on_int(0), on_list(0, 0)});
  Value v_clearedc = f_without((const Value[]){v_tntc, v_nm, on_int(0), on_list(0, 0)});
  Value v_ft1 = f_without_prefix((const Value[]){v_ft, on_add(v_nm, on_str("#")), on_int(0), on_list(0, 0)});
  Value v_rt1 = f_without((const Value[]){v_rt, v_nm, on_int(0), on_list(0, 0)});
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  Value v_ft2 = f_add_fields((const Value[]){v_nm, v_fnames, v_fvals, on_int(0), v_ft1, v_tnt, v_ft, v_rt, v_smap});
  if (on_truthy(f_taint_any((const Value[]){v_fvals, v_tnt, v_ft, v_rt, v_smap, on_int(0)}))) {
  return on_enumv("St", (Value[]){on_append(v_cleared, v_nm), on_append(v_clearedc, v_nm), v_ft2, on_append(v_rt1, v_nm), on_int(0)}, 5);
  } else {
  return on_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft2, on_append(v_rt1, v_nm), on_int(0)}, 5);
  }
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_m = on_payload(_m, 0);
  if (on_truthy(f_includes((const Value[]){v_rt, v_m}))) {
  Value v_ft2 = f_copy_fields((const Value[]){v_ft, on_add(v_m, on_str("#")), on_add(v_nm, on_str("#")), on_int(0), v_ft1});
  if (on_truthy(f_includes((const Value[]){v_tnt, v_m}))) {
  return on_enumv("St", (Value[]){on_append(v_cleared, v_nm), on_append(v_clearedc, v_nm), v_ft2, on_append(v_rt1, v_nm), on_int(0)}, 5);
  } else {
  return on_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft2, on_append(v_rt1, v_nm), on_int(0)}, 5);
  }
  } else {
  if (on_truthy(f_includes((const Value[]){v_tnt, v_m}))) {
  if (on_truthy(f_includes((const Value[]){v_tntc, v_m}))) {
  return on_enumv("St", (Value[]){on_append(v_cleared, v_nm), on_append(v_clearedc, v_nm), v_ft1, v_rt1, on_int(0)}, 5);
  } else {
  return on_enumv("St", (Value[]){on_append(v_cleared, v_nm), v_clearedc, v_ft1, v_rt1, on_int(0)}, 5);
  }
  } else {
  return on_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft1, v_rt1, on_int(0)}, 5);
  }
  }
  }
  else {
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tnt, v_ft, v_rt, v_smap}))) {
  if (on_truthy(f_is_container_expr((const Value[]){v_e, v_tntc}))) {
  return on_enumv("St", (Value[]){on_append(v_cleared, v_nm), on_append(v_clearedc, v_nm), v_ft1, v_rt1, on_int(0)}, 5);
  } else {
  return on_enumv("St", (Value[]){on_append(v_cleared, v_nm), v_clearedc, v_ft1, v_rt1, on_int(0)}, 5);
  }
  } else {
  return on_enumv("St", (Value[]){v_cleared, v_clearedc, v_ft1, v_rt1, on_int(0)}, 5);
  }
  }
  }
  return on_unit();
}
Value f_expr_bad(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_tnt = argv[1];
  Value v_tntc = argv[2];
  Value v_ctx = argv[3];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return f_b2i((const Value[]){f_is_priv_class((const Value[]){v_ctx})});
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_add(f_b2i((const Value[]){on_ne(v_ctx, on_str("quar"))}), f_expr_bad((const Value[]){v_inner, v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(f_is_priv_class((const Value[]){v_ctx})) && on_truthy(f_includes((const Value[]){v_tnt, v_nm})))) && on_truthy(on_eq(f_includes((const Value[]){v_tntc, v_nm}), on_bool(0)))))) {
  return on_int(1);
  } else {
  return on_int(0);
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_add(f_expr_bad((const Value[]){v_l, v_tnt, v_tntc, v_ctx}), f_expr_bad((const Value[]){v_r, v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_expr_bad_list((const Value[]){v_ar, on_int(0), v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_expr_bad_list((const Value[]){v_fvals, on_int(0), v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_expr_bad_list((const Value[]){v_elems, on_int(0), v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_add(f_expr_bad_list((const Value[]){v_kexprs, on_int(0), v_tnt, v_tntc, v_ctx}), f_expr_bad_list((const Value[]){v_vexprs, on_int(0), v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_add(f_expr_bad((const Value[]){v_cont, v_tnt, v_tntc, v_ctx}), f_expr_bad((const Value[]){v_idx, v_tnt, v_tntc, v_ctx}));
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_expr_bad((const Value[]){v_rec, v_tnt, v_tntc, v_ctx});
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e2 = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_x = on_payload(_m, 1);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_int(0);
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_int(0);
  }
  }
  return on_unit();
}
Value f_expr_bad_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_tnt = argv[2];
  Value v_tntc = argv[3];
  Value v_ctx = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_int(0);
  } else {
  return on_add(f_expr_bad((const Value[]){on_index(v_xs, v_i), v_tnt, v_tntc, v_ctx}), f_expr_bad_list((const Value[]){v_xs, on_add(v_i, on_int(1)), v_tnt, v_tntc, v_ctx}));
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_st;
  } else {
  { Value _m = f_check_stmt((const Value[]){on_index(v_ss, v_i), v_st, v_ctx, v_env, v_att, v_avail, v_seen});
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_c = on_payload(_m, 1);
    Value v_f = on_payload(_m, 2);
    Value v_r = on_payload(_m, 3);
    Value v_b = on_payload(_m, 4);
    Value v_l = on_payload(_m, 5);
  return f_check_stmts((const Value[]){v_ss, on_add(v_i, on_int(1)), on_enumv("St", (Value[]){v_t, v_c, v_f, v_r, v_b, v_l}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_st;
  } else {
  { Value _m = f_check_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_st, v_ctx, v_env, v_att, v_avail, v_seen});
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_c = on_payload(_m, 1);
    Value v_f = on_payload(_m, 2);
    Value v_r = on_payload(_m, 3);
    Value v_b = on_payload(_m, 4);
    Value v_l = on_payload(_m, 5);
  return f_check_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), on_enumv("St", (Value[]){v_t, v_c, v_f, v_r, v_b, v_l}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  }
  }
  return on_unit();
}
Value f_find_fn_params(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_list(0, 0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  if (on_truthy(on_eq(v_fname, v_nm))) {
  return v_ps;
  } else {
  return f_find_fn_params((const Value[]){v_ss, v_nm, on_add(v_i, on_int(1))});
  }
  }
  else {
  return f_find_fn_params((const Value[]){v_ss, v_nm, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_find_fn_body(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_list(0, 0);
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  if (on_truthy(on_eq(v_fname, v_nm))) {
  return v_body;
  } else {
  return f_find_fn_body((const Value[]){v_ss, v_nm, on_add(v_i, on_int(1))});
  }
  }
  else {
  return f_find_fn_body((const Value[]){v_ss, v_nm, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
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
  if (on_truthy(on_ge(v_i, on_len(v_ps)))) {
  return v_acc;
  } else {
  if (on_truthy(on_lt(v_i, on_len(v_ar)))) {
  if (on_truthy(f_taint_of((const Value[]){on_index(v_ar, v_i), v_tnt, v_ft, v_rt, v_smap}))) {
  return f_bind_params((const Value[]){v_ps, v_ar, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_ps, v_i)), v_tnt, v_ft, v_rt, v_smap});
  } else {
  return f_bind_params((const Value[]){v_ps, v_ar, on_add(v_i, on_int(1)), v_acc, v_tnt, v_ft, v_rt, v_smap});
  }
  } else {
  return f_bind_params((const Value[]){v_ps, v_ar, on_add(v_i, on_int(1)), v_acc, v_tnt, v_ft, v_rt, v_smap});
  }
  }
  return on_unit();
}
Value f_tainted_globals(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_tg = argv[2];
  Value v_smap = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_tg;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  if (on_truthy(f_taint_of((const Value[]){v_e, v_tg, on_list(0, 0), on_list(0, 0), v_smap}))) {
  return f_tainted_globals((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_tg, v_nm), v_smap});
  } else {
  return f_tainted_globals((const Value[]){v_ss, on_add(v_i, on_int(1)), v_tg, v_smap});
  }
  }
  else {
  return f_tainted_globals((const Value[]){v_ss, on_add(v_i, on_int(1)), v_tg, v_smap});
  }
  }
  }
  return on_unit();
}
Value f_set_minus(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_ys = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return v_acc;
  } else {
  if (on_truthy(f_includes((const Value[]){v_ys, on_index(v_xs, v_i)}))) {
  return f_set_minus((const Value[]){v_xs, v_ys, on_add(v_i, on_int(1)), v_acc});
  } else {
  return f_set_minus((const Value[]){v_xs, v_ys, on_add(v_i, on_int(1)), on_append(v_acc, on_index(v_xs, v_i))});
  }
  }
  return on_unit();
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
  if (on_truthy(f_includes((const Value[]){v_seen, v_nm}))) {
  return on_int(0);
  } else {
  Value v_bd = f_find_fn_body((const Value[]){on_field(v_env, "ss"), v_nm, on_int(0)});
  Value v_params = f_find_fn_params((const Value[]){on_field(v_env, "ss"), v_nm, on_int(0)});
  Value v_btnt = on_concat(f_bind_params((const Value[]){v_params, v_ar, on_int(0), on_list(0, 0), v_tnt, v_ft, v_rt, on_field(v_env, "smap")}), f_set_minus((const Value[]){on_field(v_env, "tglobals"), v_params, on_int(0), on_list(0, 0)}));
  { Value _m = f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_btnt, on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6), v_ctx, v_env, v_att, v_avail, on_append(v_seen, v_nm)});
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_c = on_payload(_m, 1);
    Value v_f = on_payload(_m, 2);
    Value v_r = on_payload(_m, 3);
    Value v_b = on_payload(_m, 4);
    Value v_l = on_payload(_m, 5);
  return v_b;
  }
  }
  }
  return on_unit();
}
Value f_first_bl(const Value *argv) {
  (void)argv;
  Value v_bl = argv[0];
  Value v_viol = argv[1];
  Value v_ln = argv[2];
  if (on_truthy(on_ne(v_bl, on_int(0)))) {
  return v_bl;
  } else {
  if (on_truthy(on_gt(v_viol, on_int(0)))) {
  return v_ln;
  } else {
  return on_int(0);
  }
  }
  return on_unit();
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
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_tnt = on_payload(_m, 0);
    Value v_tntc = on_payload(_m, 1);
    Value v_ft = on_payload(_m, 2);
    Value v_rt = on_payload(_m, 3);
    Value v_bad = on_payload(_m, 4);
    Value v_bl = on_payload(_m, 5);
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_b2 = on_add(on_add(v_bad, f_expr_bad((const Value[]){v_e, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_e, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  { Value _m = f_bind((const Value[]){v_nm, v_e, v_tnt, v_tntc, v_ft, v_rt, on_field(v_env, "smap")});
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t2 = on_payload(_m, 0);
    Value v_c2 = on_payload(_m, 1);
    Value v_f2 = on_payload(_m, 2);
    Value v_r2 = on_payload(_m, 3);
    Value v_z = on_payload(_m, 4);
  return on_enumv("St", (Value[]){v_t2, v_c2, v_f2, v_r2, v_b2, v_bl}, 6);
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  Value v_b2 = on_add(on_add(v_bad, f_expr_bad((const Value[]){v_e, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_e, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  { Value _m = f_bind((const Value[]){v_nm, v_e, v_tnt, v_tntc, v_ft, v_rt, on_field(v_env, "smap")});
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t2 = on_payload(_m, 0);
    Value v_c2 = on_payload(_m, 1);
    Value v_f2 = on_payload(_m, 2);
    Value v_r2 = on_payload(_m, 3);
    Value v_z = on_payload(_m, 4);
  return on_enumv("St", (Value[]){v_t2, v_c2, v_f2, v_r2, v_b2, v_bl}, 6);
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6), on_str("quar"), v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  Value v_opened = on_add(v_bad, f_b2i((const Value[]){on_eq(v_ctx, on_str("quar"))}));
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), on_str("priv"), v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  Value v_opened = on_add(v_bad, f_b2i((const Value[]){on_eq(v_ctx, on_str("quar"))}));
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), on_str("commit"), v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  Value v_opened = on_add(on_add(v_bad, f_b2i((const Value[]){on_eq(v_ctx, on_str("quar"))})), f_caps_bad((const Value[]){v_caps, on_int(0), v_env}));
  Value v_inner = on_str("priv");
  if (on_truthy(on_eq(v_ctx, on_str("commit")))) {
  if (on_truthy(v_att)) {
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), on_str("commit"), v_env, on_bool(1), f_intersect((const Value[]){v_caps, v_avail, on_int(0), on_list(0, 0)}), v_seen});
  } else {
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), on_str("commit"), v_env, on_bool(1), v_caps, v_seen});
  }
  } else {
  if (on_truthy(v_att)) {
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), v_inner, v_env, on_bool(1), f_intersect((const Value[]){v_caps, v_avail, on_int(0), on_list(0, 0)}), v_seen});
  } else {
  return f_check_stmts((const Value[]){v_bd, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_opened, v_bl}, 6), v_inner, v_env, on_bool(1), v_caps, v_seen});
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_argctx = f_expr_bad_list((const Value[]){v_ar, on_int(0), v_tnt, v_tntc, v_ctx});
  if (on_truthy(f_is_sink((const Value[]){v_nm, v_env}))) {
  Value v_notpriv = f_b2i((const Value[]){on_eq(f_is_priv_class((const Value[]){v_ctx}), on_bool(0))});
  Value v_tainted = f_b2i((const Value[]){f_taint_any((const Value[]){v_ar, v_tnt, v_ft, v_rt, on_field(v_env, "smap"), on_int(0)})});
  Value v_notcommit = f_b2i((const Value[]){on_bool(on_truthy(f_is_irrev((const Value[]){v_nm, v_env})) && on_truthy(on_ne(v_ctx, on_str("commit"))))});
  Value v_kbad = f_kind_bad((const Value[]){v_nm, v_env});
  Value v_attbad = f_b2i((const Value[]){on_bool(on_truthy(v_att) && on_truthy(on_eq(f_includes((const Value[]){v_avail, v_nm}), on_bool(0))))});
  Value v_viol = on_add(on_add(on_add(on_add(on_add(on_add(v_argctx, v_notpriv), v_tainted), v_notcommit), v_kbad), v_attbad), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(v_bad, v_viol), f_first_bl((const Value[]){v_bl, v_viol, v_ln})}, 6);
  } else {
  Value v_viol = on_add(v_argctx, f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(v_bad, v_viol), f_first_bl((const Value[]){v_bl, v_viol, v_ln})}, 6);
  }
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  Value v_cbad = on_add(on_add(f_expr_bad((const Value[]){v_c, v_tnt, v_tntc, v_ctx}), f_b2i((const Value[]){f_taint_of((const Value[]){v_c, v_tnt, v_ft, v_rt, on_field(v_env, "smap")})})), f_leak_bad((const Value[]){v_c, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  { Value _m = f_check_stmts((const Value[]){v_tb, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(v_bad, v_cbad), v_bl}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t2 = on_payload(_m, 0);
    Value v_c2 = on_payload(_m, 1);
    Value v_f2 = on_payload(_m, 2);
    Value v_r2 = on_payload(_m, 3);
    Value v_b2 = on_payload(_m, 4);
    Value v_l2 = on_payload(_m, 5);
  return f_check_stmts((const Value[]){v_eb, on_int(0), on_enumv("St", (Value[]){v_t2, v_c2, v_f2, v_r2, v_b2, v_l2}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  Value v_cbad = on_add(on_add(f_expr_bad((const Value[]){v_c, v_tnt, v_tntc, v_ctx}), f_b2i((const Value[]){f_taint_of((const Value[]){v_c, v_tnt, v_ft, v_rt, on_field(v_env, "smap")})})), f_leak_bad((const Value[]){v_c, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return f_check_stmts((const Value[]){v_wb, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(v_bad, v_cbad), v_bl}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_sbad = on_add(on_add(f_expr_bad((const Value[]){v_scrut, v_tnt, v_tntc, v_ctx}), f_b2i((const Value[]){f_taint_of((const Value[]){v_scrut, v_tnt, v_ft, v_rt, on_field(v_env, "smap")})})), f_leak_bad((const Value[]){v_scrut, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen}));
  return f_check_arms((const Value[]){v_arms, on_int(0), on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(v_bad, v_sbad), f_first_bl((const Value[]){v_bl, v_sbad, v_ln})}, 6), v_ctx, v_env, v_att, v_avail, v_seen});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_e, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_e, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, on_add(on_add(v_bad, f_expr_bad((const Value[]){v_nd, v_tnt, v_tntc, v_ctx})), f_leak_bad((const Value[]){v_nd, v_tnt, v_ft, v_rt, v_ctx, v_env, v_att, v_avail, v_seen})), v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_enumv("St", (Value[]){v_tnt, v_tntc, v_ft, v_rt, v_bad, v_bl}, 6);
  }
  }
  }
  }
  return on_unit();
}
Value f_check_program(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  Value v_sm = f_build_smap((const Value[]){v_ss});
  Value v_env = on_rec((const char*[]){"sinks", "irrev", "kinds", "allowed", "haspolicy", "smap", "ss", "tglobals"}, (Value[]){f_collect_sinks((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_irrev((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_kinds((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_find_allow((const Value[]){v_ss, on_int(0)}), f_has_allow((const Value[]){v_ss, on_int(0)}), v_sm, v_ss, f_tainted_globals((const Value[]){v_ss, on_int(0), on_list(0, 0), v_sm})}, 8);
  return f_check_stmts((const Value[]){v_ss, on_int(0), on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6), on_str("top"), v_env, on_bool(0), on_list(0, 0), on_list(0, 0)});
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Fetch") == 0) {
    Value v_src = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Import") == 0) {
    Value v_mname = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  else if (strcmp(on_enum_tag(_m), "Allow") == 0) {
    Value v_kinds = on_payload(_m, 0);
  return on_enumv("St", (Value[]){on_list(0, 0), on_list(0, 0), on_list(0, 0), on_list(0, 0), on_int(0), on_int(0)}, 6);
  }
  }
  return on_unit();
}
Value f_cost_inf(const Value *argv) {
  (void)argv;
  return on_int(1000000000);
  return on_unit();
}
Value f_imax(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  if (on_truthy(on_gt(v_a, v_b))) {
  return v_a;
  } else {
  return v_b;
  }
  return on_unit();
}
Value f_dig_val(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_index_of(on_str("0123456789"), v_c);
  return on_unit();
}
Value f_parse_int(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return f_parse_int_loop((const Value[]){v_s, on_int(0), on_int(0)});
  return on_unit();
}
Value f_parse_int_loop(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_s)))) {
  return v_acc;
  } else {
  return f_parse_int_loop((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(on_mul(v_acc, on_int(10)), f_dig_val((const Value[]){on_substring(v_s, v_i, on_add(v_i, on_int(1)))}))});
  }
  return on_unit();
}
Value f_mods_cost(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_mods)))) {
  return on_int(1);
  } else {
  if (on_truthy(on_eq(on_index(v_mods, v_i), on_str("cost")))) {
  return f_parse_int((const Value[]){on_index(v_mods, on_add(v_i, on_int(1)))});
  } else {
  return f_mods_cost((const Value[]){v_mods, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_add_costs(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_names)))) {
  return v_acc;
  } else {
  if (on_truthy(f_is_effect_mods((const Value[]){on_index(v_mods, v_j)}))) {
  return f_add_costs((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), on_append(v_acc, f_mods_cost((const Value[]){on_index(v_mods, v_j), on_int(0)}))});
  } else {
  return f_add_costs((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_collect_costs(const Value *argv) {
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
  return f_collect_costs((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_costs((const Value[]){v_names, v_mods, on_int(0), v_acc})});
  }
  else {
  return f_collect_costs((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_collect_fnames(const Value *argv) {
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
  return f_collect_fnames((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, v_fname)});
  }
  else {
  return f_collect_fnames((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_collect_fbodies(const Value *argv) {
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
  return f_collect_fbodies((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, v_body)});
  }
  else {
  return f_collect_fbodies((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_find_budget(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_sub(on_int(0), on_int(1));
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "Budget") == 0) {
    Value v_n = on_payload(_m, 0);
  return f_parse_int((const Value[]){v_n});
  }
  else {
  return f_find_budget((const Value[]){v_ss, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_cost_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_cx = argv[1];
  Value v_vis = argv[2];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_cost_call((const Value[]){v_nm, v_ar, v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return on_add(f_cost_expr((const Value[]){v_l, v_cx, v_vis}), f_cost_expr((const Value[]){v_r, v_cx, v_vis}));
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_cost_expr((const Value[]){v_inner, v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_cost_expr_list((const Value[]){v_fvals, on_int(0), v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_cost_expr_list((const Value[]){v_elems, on_int(0), v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return on_add(f_cost_expr_list((const Value[]){v_kexprs, on_int(0), v_cx, v_vis}), f_cost_expr_list((const Value[]){v_vexprs, on_int(0), v_cx, v_vis}));
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return on_add(f_cost_expr((const Value[]){v_cont, v_cx, v_vis}), f_cost_expr((const Value[]){v_idx, v_cx, v_vis}));
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_cost_expr((const Value[]){v_rec, v_cx, v_vis});
  }
  else {
  return on_int(0);
  }
  }
  return on_unit();
}
Value f_cost_expr_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_int(0);
  } else {
  return on_add(f_cost_expr((const Value[]){on_index(v_xs, v_i), v_cx, v_vis}), f_cost_expr_list((const Value[]){v_xs, on_add(v_i, on_int(1)), v_cx, v_vis}));
  }
  return on_unit();
}
Value f_cost_call(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  Value v_ac = f_cost_expr_list((const Value[]){v_ar, on_int(0), v_cx, v_vis});
  Value v_ai = f_find_index((const Value[]){on_field(v_vis, "names"), v_nm});
  if (on_truthy(on_ge(v_ai, on_int(0)))) {
  return on_add(v_ac, on_index(on_field(v_vis, "vals"), v_ai));
  } else {
  Value v_fi = f_find_index((const Value[]){on_field(v_cx, "fnames"), v_nm});
  if (on_truthy(on_ge(v_fi, on_int(0)))) {
  Value v_vis1 = on_rec((const char*[]){"names", "vals"}, (Value[]){on_concat(on_list((Value[]){v_nm}, 1), on_field(v_vis, "names")), on_concat(on_list((Value[]){on_int(0)}, 1), on_field(v_vis, "vals"))}, 2);
  Value v_b1 = f_cost_stmts((const Value[]){on_index(on_field(v_cx, "fbodies"), v_fi), on_int(0), v_cx, v_vis1});
  Value v_vis2 = on_rec((const char*[]){"names", "vals"}, (Value[]){on_concat(on_list((Value[]){v_nm}, 1), on_field(v_vis, "names")), on_concat(on_list((Value[]){v_b1}, 1), on_field(v_vis, "vals"))}, 2);
  Value v_b2 = f_cost_stmts((const Value[]){on_index(on_field(v_cx, "fbodies"), v_fi), on_int(0), v_cx, v_vis2});
  if (on_truthy(on_eq(v_b1, v_b2))) {
  return on_add(v_ac, v_b1);
  } else {
  return on_add(v_ac, f_cost_inf(0));
  }
  } else {
  Value v_ci = f_find_index((const Value[]){on_field(v_cx, "cnames"), v_nm});
  if (on_truthy(on_ge(v_ci, on_int(0)))) {
  return on_add(v_ac, on_index(on_field(v_cx, "ccosts"), v_ci));
  } else {
  return v_ac;
  }
  }
  }
  return on_unit();
}
Value f_max_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_int(0);
  } else {
  return f_imax((const Value[]){f_cost_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_cx, v_vis}), f_max_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), v_cx, v_vis})});
  }
  return on_unit();
}
Value f_cost_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cx = argv[1];
  Value v_vis = argv[2];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_cost_expr((const Value[]){v_e, v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_cost_expr((const Value[]){v_e, v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_cost_call((const Value[]){v_nm, v_ar, v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_cost_expr((const Value[]){v_e, v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_cost_stmts((const Value[]){v_bd, on_int(0), v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_cost_stmts((const Value[]){v_bd, on_int(0), v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_cost_stmts((const Value[]){v_bd, on_int(0), v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_cost_stmts((const Value[]){v_bd, on_int(0), v_cx, v_vis});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return on_add(f_cost_expr((const Value[]){v_c, v_cx, v_vis}), f_imax((const Value[]){f_cost_stmts((const Value[]){v_tb, on_int(0), v_cx, v_vis}), f_cost_stmts((const Value[]){v_eb, on_int(0), v_cx, v_vis})}));
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  if (on_truthy(on_bool(on_truthy(on_gt(f_cost_expr((const Value[]){v_c, v_cx, v_vis}), on_int(0))) || on_truthy(on_gt(f_cost_stmts((const Value[]){v_wb, on_int(0), v_cx, v_vis}), on_int(0)))))) {
  return f_cost_inf(0);
  } else {
  return on_int(0);
  }
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return on_add(f_cost_expr((const Value[]){v_scrut, v_cx, v_vis}), f_max_arms((const Value[]){v_arms, on_int(0), v_cx, v_vis}));
  }
  else {
  return f_cost_expr((const Value[]){v_nd, v_cx, v_vis});
  }
  }
  return on_unit();
}
Value f_cost_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_cx = argv[2];
  Value v_vis = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return on_int(0);
  } else {
  return on_add(f_cost_stmt((const Value[]){on_index(v_ss, v_i), v_cx, v_vis}), f_cost_stmts((const Value[]){v_ss, on_add(v_i, on_int(1)), v_cx, v_vis}));
  }
  return on_unit();
}
Value f_cost_check(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  Value v_bud = f_find_budget((const Value[]){v_ss, on_int(0)});
  if (on_truthy(on_lt(v_bud, on_int(0)))) {
  return on_int(0);
  } else {
  Value v_cx = on_rec((const char*[]){"fnames", "fbodies", "cnames", "ccosts"}, (Value[]){f_collect_fnames((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_fbodies((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_sinks((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_costs((const Value[]){v_ss, on_int(0), on_list(0, 0)})}, 4);
  if (on_truthy(on_gt(f_cost_stmts((const Value[]){v_ss, on_int(0), v_cx, on_rec((const char*[]){"names", "vals"}, (Value[]){on_list(0, 0), on_list(0, 0)}, 2)}), v_bud))) {
  return on_int(1);
  } else {
  return on_int(0);
  }
  }
  }
  else {
  return on_int(0);
  }
  }
  return on_unit();
}
Value f_imin(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  if (on_truthy(on_lt(v_a, v_b))) {
  return v_a;
  } else {
  return v_b;
  }
  return on_unit();
}
Value f_mods_creq(const Value *argv) {
  (void)argv;
  Value v_mods = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_mods)))) {
  return on_int(0);
  } else {
  if (on_truthy(on_eq(on_index(v_mods, v_i), on_str("confidence")))) {
  return f_parse_int((const Value[]){on_index(v_mods, on_add(v_i, on_int(1)))});
  } else {
  return f_mods_creq((const Value[]){v_mods, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_add_creq(const Value *argv) {
  (void)argv;
  Value v_names = argv[0];
  Value v_mods = argv[1];
  Value v_j = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_j, on_len(v_names)))) {
  return v_acc;
  } else {
  if (on_truthy(f_is_effect_mods((const Value[]){on_index(v_mods, v_j)}))) {
  return f_add_creq((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), on_append(v_acc, f_mods_creq((const Value[]){on_index(v_mods, v_j), on_int(0)}))});
  } else {
  return f_add_creq((const Value[]){v_names, v_mods, on_add(v_j, on_int(1)), v_acc});
  }
  }
  return on_unit();
}
Value f_collect_creq(const Value *argv) {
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
  return f_collect_creq((const Value[]){v_ss, on_add(v_i, on_int(1)), f_add_creq((const Value[]){v_names, v_mods, on_int(0), v_acc})});
  }
  else {
  return f_collect_creq((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_hundreds(const Value *argv) {
  (void)argv;
  Value v_n = argv[0];
  Value v_acc = argv[1];
  if (on_truthy(on_le(v_n, on_int(0)))) {
  return v_acc;
  } else {
  return f_hundreds((const Value[]){on_sub(v_n, on_int(1)), on_append(v_acc, on_int(100))});
  }
  return on_unit();
}
Value f_cret_lookup(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_rq = argv[1];
  Value v_idx = f_find_index((const Value[]){on_field(v_rq, "fnames"), v_nm});
  if (on_truthy(on_ge(v_idx, on_int(0)))) {
  if (on_truthy(on_lt(v_idx, on_len(on_field(v_rq, "cret"))))) {
  return on_index(on_field(v_rq, "cret"), v_idx);
  } else {
  return on_int(100);
  }
  } else {
  return on_int(100);
  }
  return on_unit();
}
Value f_cret_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cn = argv[2];
  Value v_cv = argv[3];
  Value v_rq = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_int(100);
  } else {
  return f_imin((const Value[]){f_cret_body((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_cn, v_cv, v_rq}), f_cret_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  }
  return on_unit();
}
Value f_tail_from(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_list(0, 0);
  } else {
  return on_concat(on_list((Value[]){on_index(v_xs, v_i)}, 1), f_tail_from((const Value[]){v_xs, on_add(v_i, on_int(1))}));
  }
  return on_unit();
}
Value f_cret_body(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_cn = argv[2];
  Value v_cv = argv[3];
  Value v_rq = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_int(100);
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), on_concat(on_list((Value[]){v_nm}, 1), v_cn), on_concat(on_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), on_concat(on_list((Value[]){v_nm}, 1), v_cn), on_concat(on_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_imin((const Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return f_imin((const Value[]){f_imin((const Value[]){f_cret_body((const Value[]){v_tb, on_int(0), v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_eb, on_int(0), v_cn, v_cv, v_rq})}), f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_imin((const Value[]){f_cret_body((const Value[]){v_wb, on_int(0), v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_imin((const Value[]){f_cret_arms((const Value[]){v_arms, on_int(0), v_cn, v_cv, v_rq}), f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_cret_body((const Value[]){on_concat(v_bd, f_tail_from((const Value[]){v_body, on_add(v_i, on_int(1))})), on_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_cret_body((const Value[]){on_concat(v_bd, f_tail_from((const Value[]){v_body, on_add(v_i, on_int(1))})), on_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_cret_body((const Value[]){on_concat(v_bd, f_tail_from((const Value[]){v_body, on_add(v_i, on_int(1))})), on_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_cret_body((const Value[]){on_concat(v_bd, f_tail_from((const Value[]){v_body, on_add(v_i, on_int(1))})), on_int(0), v_cn, v_cv, v_rq});
  }
  else {
  return f_cret_body((const Value[]){v_body, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq});
  }
  }
  }
  return on_unit();
}
Value f_build_cret(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_rq = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_ss, v_i);
  if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_body = on_payload(_m, 2);
  return f_build_cret((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, f_cret_body((const Value[]){v_body, on_int(0), on_list(0, 0), on_list(0, 0), v_rq})), v_rq});
  }
  else {
  return f_build_cret((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc, v_rq});
  }
  }
  }
  return on_unit();
}
Value f_cret_eq(const Value *argv) {
  (void)argv;
  Value v_a = argv[0];
  Value v_b = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_a)))) {
  return on_bool(1);
  } else {
  if (on_truthy(on_eq(on_index(v_a, v_i), on_index(v_b, v_i)))) {
  return f_cret_eq((const Value[]){v_a, v_b, on_add(v_i, on_int(1))});
  } else {
  return on_bool(0);
  }
  }
  return on_unit();
}
Value f_build_cret_fix(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_fnames = argv[1];
  Value v_prev = argv[2];
  Value v_rq = on_rec((const char*[]){"names", "reqs", "fnames", "flowset", "cret"}, (Value[]){on_list(0, 0), on_list(0, 0), v_fnames, on_list(0, 0), v_prev}, 5);
  Value v_next = f_build_cret((const Value[]){v_ss, on_int(0), on_list(0, 0), v_rq});
  if (on_truthy(on_bool(on_truthy(on_eq(on_len(v_next), on_len(v_prev))) && on_truthy(f_cret_eq((const Value[]){v_next, v_prev, on_int(0)}))))) {
  return v_next;
  } else {
  return f_build_cret_fix((const Value[]){v_ss, v_fnames, v_next});
  }
  return on_unit();
}
Value f_conf_of(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_cn = argv[1];
  Value v_cv = argv[2];
  Value v_rq = argv[3];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_parse_int((const Value[]){v_conf});
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  Value v_idx = f_find_index((const Value[]){v_cn, v_nm});
  if (on_truthy(on_ge(v_idx, on_int(0)))) {
  return on_index(v_cv, v_idx);
  } else {
  return on_int(100);
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  return f_imin((const Value[]){f_conf_of((const Value[]){v_l, v_cn, v_cv, v_rq}), f_conf_of((const Value[]){v_r, v_cn, v_cv, v_rq})});
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  if (on_truthy(f_includes((const Value[]){on_field(v_rq, "fnames"), v_nm}))) {
  return f_imin((const Value[]){f_conf_flow_min((const Value[]){v_ar, v_nm, on_int(0), v_cn, v_cv, v_rq}), f_cret_lookup((const Value[]){v_nm, v_rq})});
  } else {
  return f_conf_min_list((const Value[]){v_ar, on_int(0), v_cn, v_cv, v_rq});
  }
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_fnames = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_conf_min_list((const Value[]){v_fvals, on_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_conf_min_list((const Value[]){v_elems, on_int(0), v_cn, v_cv, v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kexprs = on_payload(_m, 0);
    Value v_vexprs = on_payload(_m, 1);
  return f_imin((const Value[]){f_conf_min_list((const Value[]){v_kexprs, on_int(0), v_cn, v_cv, v_rq}), f_conf_min_list((const Value[]){v_vexprs, on_int(0), v_cn, v_cv, v_rq})});
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx2 = on_payload(_m, 1);
  return f_conf_of((const Value[]){v_cont, v_cn, v_cv, v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_conf_of((const Value[]){v_rec, v_cn, v_cv, v_rq});
  }
  else {
  return on_int(100);
  }
  }
  return on_unit();
}
Value f_conf_min_list(const Value *argv) {
  (void)argv;
  Value v_xs = argv[0];
  Value v_i = argv[1];
  Value v_cn = argv[2];
  Value v_cv = argv[3];
  Value v_rq = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_xs)))) {
  return on_int(100);
  } else {
  return f_imin((const Value[]){f_conf_of((const Value[]){on_index(v_xs, v_i), v_cn, v_cv, v_rq}), f_conf_min_list((const Value[]){v_xs, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  }
  return on_unit();
}
Value f_conf_flow_min(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_cn = argv[3];
  Value v_cv = argv[4];
  Value v_rq = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_int(100);
  } else {
  if (on_truthy(f_includes((const Value[]){on_field(v_rq, "flowset"), on_add(on_add(v_nm, on_str("#")), v_i)}))) {
  return f_imin((const Value[]){f_conf_of((const Value[]){on_index(v_ar, v_i), v_cn, v_cv, v_rq}), f_conf_flow_min((const Value[]){v_ar, v_nm, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq})});
  } else {
  return f_conf_flow_min((const Value[]){v_ar, v_nm, on_add(v_i, on_int(1)), v_cn, v_cv, v_rq});
  }
  }
  return on_unit();
}
Value f_conf_args_bad(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_req = argv[2];
  Value v_cn = argv[3];
  Value v_cv = argv[4];
  Value v_rq = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_int(0);
  } else {
  return on_add(f_b2i((const Value[]){on_lt(f_conf_of((const Value[]){on_index(v_ar, v_i), v_cn, v_cv, v_rq}), v_req)}), f_conf_args_bad((const Value[]){v_ar, on_add(v_i, on_int(1)), v_req, v_cn, v_cv, v_rq}));
  }
  return on_unit();
}
Value f_req_of(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_rq = argv[1];
  Value v_ri = f_find_index((const Value[]){on_field(v_rq, "names"), v_nm});
  if (on_truthy(on_ge(v_ri, on_int(0)))) {
  return on_index(on_field(v_rq, "reqs"), v_ri);
  } else {
  return on_int(0);
  }
  return on_unit();
}
Value f_conf_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_cst = argv[1];
  Value v_rq = argv[2];
  { Value _m = v_cst;
  if (strcmp(on_enum_tag(_m), "Cst") == 0) {
    Value v_cn = on_payload(_m, 0);
    Value v_cv = on_payload(_m, 1);
    Value v_bad = on_payload(_m, 2);
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_enumv("Cst", (Value[]){on_concat(on_list((Value[]){v_nm}, 1), v_cn), on_concat(on_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_bad}, 3);
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return on_enumv("Cst", (Value[]){on_concat(on_list((Value[]){v_nm}, 1), v_cn), on_concat(on_list((Value[]){f_conf_of((const Value[]){v_e, v_cn, v_cv, v_rq})}, 1), v_cv), v_bad}, 3);
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  if (on_truthy(f_includes((const Value[]){on_field(v_rq, "names"), v_nm}))) {
  return on_enumv("Cst", (Value[]){v_cn, v_cv, on_add(v_bad, f_conf_args_bad((const Value[]){v_ar, on_int(0), f_req_of((const Value[]){v_nm, v_rq}), v_cn, v_cv, v_rq}))}, 3);
  } else {
  return on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3);
  }
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_conf_stmts((const Value[]){v_bd, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_conf_stmts((const Value[]){v_bd, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_conf_stmts((const Value[]){v_bd, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_conf_stmts((const Value[]){v_bd, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  { Value _m = f_conf_stmts((const Value[]){v_tb, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  if (strcmp(on_enum_tag(_m), "Cst") == 0) {
    Value v_cn2 = on_payload(_m, 0);
    Value v_cv2 = on_payload(_m, 1);
    Value v_b2 = on_payload(_m, 2);
  return f_conf_stmts((const Value[]){v_eb, on_int(0), on_enumv("Cst", (Value[]){v_cn2, v_cv2, v_b2}, 3), v_rq});
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_conf_stmts((const Value[]){v_wb, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_conf_arms((const Value[]){v_arms, on_int(0), on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3), v_rq});
  }
  else {
  return on_enumv("Cst", (Value[]){v_cn, v_cv, v_bad}, 3);
  }
  }
  }
  }
  return on_unit();
}
Value f_conf_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_cst = argv[2];
  Value v_rq = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_cst;
  } else {
  { Value _m = f_conf_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_cst, v_rq});
  if (strcmp(on_enum_tag(_m), "Cst") == 0) {
    Value v_cn = on_payload(_m, 0);
    Value v_cv = on_payload(_m, 1);
    Value v_b = on_payload(_m, 2);
  return f_conf_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), on_enumv("Cst", (Value[]){v_cn, v_cv, v_b}, 3), v_rq});
  }
  }
  }
  return on_unit();
}
Value f_conf_stmts(const Value *argv) {
  (void)argv;
  Value v_ss = argv[0];
  Value v_i = argv[1];
  Value v_cst = argv[2];
  Value v_rq = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ss)))) {
  return v_cst;
  } else {
  { Value _m = f_conf_stmt((const Value[]){on_index(v_ss, v_i), v_cst, v_rq});
  if (strcmp(on_enum_tag(_m), "Cst") == 0) {
    Value v_cn = on_payload(_m, 0);
    Value v_cv = on_payload(_m, 1);
    Value v_b = on_payload(_m, 2);
  return f_conf_stmts((const Value[]){v_ss, on_add(v_i, on_int(1)), on_enumv("Cst", (Value[]){v_cn, v_cv, v_b}, 3), v_rq});
  }
  }
  }
  return on_unit();
}
Value f_conf_check(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  Value v_sm = f_build_smap((const Value[]){v_ss});
  Value v_cret = f_build_cret_fix((const Value[]){v_ss, on_field(v_sm, "names"), f_hundreds((const Value[]){on_len(on_field(v_sm, "names")), on_list(0, 0)})});
  Value v_rq = on_rec((const char*[]){"names", "reqs", "fnames", "flowset", "cret"}, (Value[]){f_collect_sinks((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_creq((const Value[]){v_ss, on_int(0), on_list(0, 0)}), on_field(v_sm, "names"), on_field(v_sm, "flowset"), v_cret}, 5);
  { Value _m = f_conf_stmts((const Value[]){v_ss, on_int(0), on_enumv("Cst", (Value[]){on_list(0, 0), on_list(0, 0), on_int(0)}, 3), v_rq});
  if (strcmp(on_enum_tag(_m), "Cst") == 0) {
    Value v_cn = on_payload(_m, 0);
    Value v_cv = on_payload(_m, 1);
    Value v_b = on_payload(_m, 2);
  if (on_truthy(on_gt(v_b, on_int(0)))) {
  return on_int(1);
  } else {
  return on_int(0);
  }
  }
  }
  }
  else {
  return on_int(0);
  }
  }
  return on_unit();
}
Value f_prog_stmts(const Value *argv) {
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
Value f_collect_imports(const Value *argv) {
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
  return f_collect_imports((const Value[]){v_stmts, on_add(v_i, on_int(1)), v_loaded, v_defs});
  } else {
  Value v_modstmts = f_prog_stmts((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){on_loadSource(v_m)})})});
  { Value _m = f_collect_imports((const Value[]){v_modstmts, on_int(0), on_append(v_loaded, v_m), v_defs});
  if (strcmp(on_enum_tag(_m), "IRc") == 0) {
    Value v_loaded2 = on_payload(_m, 0);
    Value v_defs2 = on_payload(_m, 1);
  return f_collect_imports((const Value[]){v_stmts, on_add(v_i, on_int(1)), v_loaded2, on_concat(v_defs2, v_modstmts)});
  }
  }
  }
  }
  else {
  return f_collect_imports((const Value[]){v_stmts, on_add(v_i, on_int(1)), v_loaded, v_defs});
  }
  }
  }
  return on_unit();
}
Value f_resolve_all(const Value *argv) {
  (void)argv;
  Value v_mainsrc = argv[0];
  Value v_mainstmts = f_prog_stmts((const Value[]){f_parse_program((const Value[]){f_lex((const Value[]){v_mainsrc})})});
  { Value _m = f_collect_imports((const Value[]){v_mainstmts, on_int(0), on_list(0, 0), on_list(0, 0)});
  if (strcmp(on_enum_tag(_m), "IRc") == 0) {
    Value v_loaded = on_payload(_m, 0);
    Value v_defs = on_payload(_m, 1);
  return on_concat(v_defs, v_mainstmts);
  }
  }
  return on_unit();
}
Value f_wf_builtin(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  return on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_nm, on_str("len"))) || on_truthy(on_eq(v_nm, on_str("append"))))) || on_truthy(on_eq(v_nm, on_str("has_key"))))) || on_truthy(on_eq(v_nm, on_str("get_or"))))) || on_truthy(on_eq(v_nm, on_str("keys"))))) || on_truthy(on_eq(v_nm, on_str("values"))))) || on_truthy(on_eq(v_nm, on_str("substring"))))) || on_truthy(on_eq(v_nm, on_str("index_of"))))) || on_truthy(on_eq(v_nm, on_str("contains"))))) || on_truthy(on_eq(v_nm, on_str("starts_with"))))) || on_truthy(on_eq(v_nm, on_str("ends_with"))))) || on_truthy(on_eq(v_nm, on_str("to_upper"))))) || on_truthy(on_eq(v_nm, on_str("to_lower"))))) || on_truthy(on_eq(v_nm, on_str("trim"))))) || on_truthy(on_eq(v_nm, on_str("replace"))))) || on_truthy(on_eq(v_nm, on_str("split"))))) || on_truthy(on_eq(v_nm, on_str("loadSource"))))) || on_truthy(on_eq(v_nm, on_str("abs"))))) || on_truthy(on_eq(v_nm, on_str("min"))))) || on_truthy(on_eq(v_nm, on_str("max"))))) || on_truthy(on_eq(v_nm, on_str("mod"))))) || on_truthy(on_eq(v_nm, on_str("concat"))))) || on_truthy(on_eq(v_nm, on_str("writeFile"))))) || on_truthy(on_eq(v_nm, on_str("listDir"))))) || on_truthy(on_eq(v_nm, on_str("makeDir"))))) || on_truthy(on_eq(v_nm, on_str("fileExists"))))) || on_truthy(on_eq(v_nm, on_str("readPath"))))) || on_truthy(on_eq(v_nm, on_str("getEnv"))))) || on_truthy(on_eq(v_nm, on_str("runCmd"))))) || on_truthy(on_eq(v_nm, on_str("int_to_str"))))) || on_truthy(on_eq(v_nm, on_str("to_dec"))))) || on_truthy(on_eq(v_nm, on_str("to_int"))));
  return on_unit();
}
Value f_wf_decl_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_acc;
  } else {
  return f_wf_decl_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), on_concat(v_acc, on_field(on_index(v_arms, v_i), "binds"))})});
  }
  return on_unit();
}
Value f_wf_decl_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Grant") == 0) {
    Value v_names = on_payload(_m, 0);
    Value v_mods = on_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), on_concat(v_acc, v_names)});
  }
  else if (strcmp(on_enum_tag(_m), "TypeDecl") == 0) {
    Value v_tname = on_payload(_m, 0);
    Value v_vnames = on_payload(_m, 1);
    Value v_ptypes = on_payload(_m, 2);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), on_concat(on_append(v_acc, v_tname), v_vnames)});
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_fbody = on_payload(_m, 2);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_fbody, on_int(0), on_concat(on_append(v_acc, v_fname), v_ps)})});
  }
  else if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, v_nm)});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, v_nm)});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_eb, on_int(0), f_wf_decl_stmts((const Value[]){v_tb, on_int(0), v_acc})})});
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_wb, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_stmts((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), f_wf_decl_arms((const Value[]){v_arms, on_int(0), v_acc})});
  }
  else {
  return f_wf_decl_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_wf_known(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_decls = argv[1];
  if (on_truthy(f_includes((const Value[]){v_decls, v_nm}))) {
  return on_bool(1);
  } else {
  return f_wf_builtin((const Value[]){v_nm});
  }
  return on_unit();
}
Value f_wf_call(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_ar = argv[1];
  Value v_ln = argv[2];
  Value v_ss = argv[3];
  Value v_decls = argv[4];
  Value v_fnames = argv[5];
  if (on_truthy(f_includes((const Value[]){v_fnames, v_nm}))) {
  Value v_np = on_len(f_find_fn_params((const Value[]){v_ss, v_nm, on_int(0)}));
  if (on_truthy(on_eq(on_len(v_ar), v_np))) {
  return on_str("");
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_add(on_str("line "), f_int_to_str((const Value[]){v_ln})), on_str(": wrong number of arguments to '")), v_nm), on_str("': expected ")), f_int_to_str((const Value[]){v_np})), on_str(", got ")), f_int_to_str((const Value[]){on_len(v_ar)}));
  }
  } else {
  if (on_truthy(f_wf_known((const Value[]){v_nm, v_decls}))) {
  return on_str("");
  } else {
  return on_add(on_add(on_str("call to undefined function '"), v_nm), on_str("'"));
  }
  }
  return on_unit();
}
Value f_wf_exprs(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_ss = argv[2];
  Value v_decls = argv[3];
  Value v_fnames = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_str("");
  } else {
  Value v_x = f_wf_expr((const Value[]){on_index(v_ar, v_i), v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_exprs((const Value[]){v_ar, on_add(v_i, on_int(1)), v_ss, v_decls, v_fnames});
  }
  }
  return on_unit();
}
Value f_wf_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_ss = argv[1];
  Value v_decls = argv[2];
  Value v_fnames = argv[3];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  if (on_truthy(f_wf_known((const Value[]){v_nm, v_decls}))) {
  return on_str("");
  } else {
  return on_add(on_add(on_str("undefined name '"), v_nm), on_str("'"));
  }
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_a = f_wf_call((const Value[]){v_nm, v_ar, v_ln, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_a, on_str("")))) {
  return v_a;
  } else {
  return f_wf_exprs((const Value[]){v_ar, on_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  Value v_x = f_wf_expr((const Value[]){v_l, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_expr((const Value[]){v_r, v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_e2 = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_wf_expr((const Value[]){v_e2, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_wf_exprs((const Value[]){v_fvals, on_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_wf_exprs((const Value[]){v_elems, on_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = on_payload(_m, 0);
    Value v_vx = on_payload(_m, 1);
  Value v_x = f_wf_exprs((const Value[]){v_kx, on_int(0), v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_exprs((const Value[]){v_vx, on_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  Value v_x = f_wf_expr((const Value[]){v_cont, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_expr((const Value[]){v_idx, v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_wf_expr((const Value[]){v_rec, v_ss, v_decls, v_fnames});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_wf_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_ss = argv[2];
  Value v_decls = argv[3];
  Value v_fnames = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_str("");
  } else {
  Value v_x = f_wf_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), v_ss, v_decls, v_fnames});
  }
  }
  return on_unit();
}
Value f_wf_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_ss = argv[2];
  Value v_decls = argv[3];
  Value v_fnames = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_str("");
  } else {
  Value v_here = f_wf_stmt((const Value[]){on_index(v_body, v_i), v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_here, on_str("")))) {
  return v_here;
  } else {
  return f_wf_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_ss, v_decls, v_fnames});
  }
  }
  return on_unit();
}
Value f_wf_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_ss = argv[1];
  Value v_decls = argv[2];
  Value v_fnames = argv[3];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_wf_expr((const Value[]){v_e, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_wf_expr((const Value[]){v_e, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_wf_expr((const Value[]){v_e, v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_a = f_wf_call((const Value[]){v_nm, v_ar, v_ln, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_a, on_str("")))) {
  return v_a;
  } else {
  return f_wf_exprs((const Value[]){v_ar, on_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  Value v_x = f_wf_expr((const Value[]){v_c, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  Value v_y = f_wf_stmts((const Value[]){v_tb, on_int(0), v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_y, on_str("")))) {
  return v_y;
  } else {
  return f_wf_stmts((const Value[]){v_eb, on_int(0), v_ss, v_decls, v_fnames});
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  Value v_x = f_wf_expr((const Value[]){v_c, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_stmts((const Value[]){v_wb, on_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_bd, on_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_bd, on_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_bd, on_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_wf_stmts((const Value[]){v_bd, on_int(0), v_ss, v_decls, v_fnames});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  Value v_x = f_wf_expr((const Value[]){v_scrut, v_ss, v_decls, v_fnames});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_wf_arms((const Value[]){v_arms, on_int(0), v_ss, v_decls, v_fnames});
  }
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_fbody = on_payload(_m, 2);
  return f_wf_stmts((const Value[]){v_fbody, on_int(0), v_ss, v_decls, v_fnames});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_wellformed(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return f_wf_stmts((const Value[]){v_ss, on_int(0), v_ss, f_wf_decl_stmts((const Value[]){v_ss, on_int(0), on_list(0, 0)}), f_collect_fnames((const Value[]){v_ss, on_int(0), on_list(0, 0)})});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_tc_btype(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_nm, on_str("len"))) || on_truthy(on_eq(v_nm, on_str("index_of"))))) || on_truthy(on_eq(v_nm, on_str("to_int")))))) {
  return on_str("int");
  } else {
  if (on_truthy(on_eq(v_nm, on_str("to_dec")))) {
  return on_str("dec");
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_nm, on_str("substring"))) || on_truthy(on_eq(v_nm, on_str("to_upper"))))) || on_truthy(on_eq(v_nm, on_str("to_lower"))))) || on_truthy(on_eq(v_nm, on_str("trim"))))) || on_truthy(on_eq(v_nm, on_str("replace")))))) {
  return on_str("str");
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_nm, on_str("has_key"))) || on_truthy(on_eq(v_nm, on_str("contains"))))) || on_truthy(on_eq(v_nm, on_str("starts_with"))))) || on_truthy(on_eq(v_nm, on_str("ends_with"))))) || on_truthy(on_eq(v_nm, on_str("fileExists")))))) {
  return on_str("bool");
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_nm, on_str("keys"))) || on_truthy(on_eq(v_nm, on_str("values"))))) || on_truthy(on_eq(v_nm, on_str("split"))))) || on_truthy(on_eq(v_nm, on_str("listDir"))))) || on_truthy(on_eq(v_nm, on_str("append")))))) {
  return on_str("list");
  } else {
  return on_str("any");
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_tc_isrec(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (on_truthy(on_eq(v_t, on_str("rec")))) {
  return on_bool(1);
  } else {
  return on_starts_with(v_t, on_str("rec:"));
  }
  return on_unit();
}
Value f_tc_islist(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (on_truthy(on_eq(v_t, on_str("list")))) {
  return on_bool(1);
  } else {
  return on_starts_with(v_t, on_str("list:"));
  }
  return on_unit();
}
Value f_tc_coarse(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (on_truthy(f_tc_isrec((const Value[]){v_t}))) {
  return on_str("rec");
  } else {
  return v_t;
  }
  return on_unit();
}
Value f_tc_rec_has(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  Value v_f = argv[1];
  if (on_truthy(on_eq(v_t, on_str("rec")))) {
  return on_bool(1);
  } else {
  return on_contains(v_t, on_add(on_add(on_str("|"), v_f), on_str("=")));
  }
  return on_unit();
}
Value f_tc_rec_ftype(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  Value v_f = argv[1];
  if (on_truthy(on_eq(f_tc_rec_has((const Value[]){v_t, v_f}), on_bool(0)))) {
  return on_str("any");
  } else {
  if (on_truthy(on_eq(v_t, on_str("rec")))) {
  return on_str("any");
  } else {
  Value v_k = on_add(on_add(on_str("|"), v_f), on_str("="));
  Value v_rest = on_substring(v_t, on_add(on_index_of(v_t, v_k), on_len(v_k)), on_len(v_t));
  return on_substring(v_rest, on_int(0), on_index_of(v_rest, on_str("|")));
  }
  }
  return on_unit();
}
Value f_tc_list_elem(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (on_truthy(on_starts_with(v_t, on_str("list:")))) {
  return on_substring(v_t, on_int(5), on_len(v_t));
  } else {
  return on_str("any");
  }
  return on_unit();
}
Value f_tc_disp(const Value *argv) {
  (void)argv;
  Value v_t = argv[0];
  if (on_truthy(on_eq(v_t, on_str("int")))) {
  return on_str("a number");
  } else {
  if (on_truthy(on_eq(v_t, on_str("dec")))) {
  return on_str("a decimal");
  } else {
  if (on_truthy(on_eq(v_t, on_str("str")))) {
  return on_str("a string");
  } else {
  if (on_truthy(on_eq(v_t, on_str("bool")))) {
  return on_str("a bool");
  } else {
  if (on_truthy(f_tc_islist((const Value[]){v_t}))) {
  return on_str("a list");
  } else {
  if (on_truthy(on_eq(v_t, on_str("map")))) {
  return on_str("a map");
  } else {
  if (on_truthy(f_tc_isrec((const Value[]){v_t}))) {
  return on_str("a record");
  } else {
  return on_str("a value");
  }
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_tc_recstr_s(const Value *argv) {
  (void)argv;
  Value v_fnames = argv[0];
  Value v_fvals = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_fnames)))) {
  return v_acc;
  } else {
  return f_tc_recstr_s((const Value[]){v_fnames, v_fvals, on_add(v_i, on_int(1)), on_add(on_add(on_add(on_add(v_acc, on_index(v_fnames, v_i)), on_str("=")), f_tc_coarse((const Value[]){f_tc_shallow((const Value[]){on_index(v_fvals, v_i)})})), on_str("|"))});
  }
  return on_unit();
}
Value f_tc_recstr_e(const Value *argv) {
  (void)argv;
  Value v_fnames = argv[0];
  Value v_fvals = argv[1];
  Value v_i = argv[2];
  Value v_acc = argv[3];
  Value v_pairs = argv[4];
  Value v_fnrets = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_fnames)))) {
  return v_acc;
  } else {
  return f_tc_recstr_e((const Value[]){v_fnames, v_fvals, on_add(v_i, on_int(1)), on_add(on_add(on_add(on_add(v_acc, on_index(v_fnames, v_i)), on_str("=")), f_tc_coarse((const Value[]){f_tc_etype((const Value[]){on_index(v_fvals, v_i), v_pairs, v_fnrets})})), on_str("|")), v_pairs, v_fnrets});
  }
  return on_unit();
}
Value f_tc_allsame(const Value *argv) {
  (void)argv;
  Value v_elems = argv[0];
  Value v_i = argv[1];
  Value v_t = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_elems)))) {
  return v_t;
  } else {
  if (on_truthy(on_eq(f_tc_shallow((const Value[]){on_index(v_elems, v_i)}), v_t))) {
  return f_tc_allsame((const Value[]){v_elems, on_add(v_i, on_int(1)), v_t});
  } else {
  return on_str("mixed");
  }
  }
  return on_unit();
}
Value f_tc_listty(const Value *argv) {
  (void)argv;
  Value v_elems = argv[0];
  if (on_truthy(on_eq(on_len(v_elems), on_int(0)))) {
  return on_str("list");
  } else {
  Value v_t0 = f_tc_shallow((const Value[]){on_index(v_elems, on_int(0))});
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_t0, on_str("int"))) || on_truthy(on_eq(v_t0, on_str("str"))))) || on_truthy(on_eq(v_t0, on_str("bool")))))) {
  if (on_truthy(on_eq(f_tc_allsame((const Value[]){v_elems, on_int(1), v_t0}), v_t0))) {
  return on_add(on_str("list:"), v_t0);
  } else {
  return on_str("list");
  }
  } else {
  return on_str("list");
  }
  }
  return on_unit();
}
Value f_tc_shallow(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_str("int");
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_str("dec");
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_str("str");
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_str("bool");
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  return f_tc_btype((const Value[]){v_nm});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_tc_recstr_s((const Value[]){v_rfn, v_fvals, on_int(0), on_str("rec:|")});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_tc_listty((const Value[]){v_elems});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = on_payload(_m, 0);
    Value v_vx = on_payload(_m, 1);
  return on_str("map");
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  if (on_truthy(on_eq(v_op, on_str("+")))) {
  if (on_truthy(on_bool(on_truthy(on_eq(f_tc_shallow((const Value[]){v_l}), on_str("int"))) && on_truthy(on_eq(f_tc_shallow((const Value[]){v_r}), on_str("int")))))) {
  return on_str("int");
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(f_tc_shallow((const Value[]){v_l}), on_str("dec"))) && on_truthy(on_eq(f_tc_shallow((const Value[]){v_r}), on_str("dec")))))) {
  return on_str("dec");
  } else {
  return on_str("any");
  }
  }
  } else {
  if (on_truthy(on_eq(v_op, on_str("/")))) {
  return on_str("dec");
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("-"))) || on_truthy(on_eq(v_op, on_str("*"))))) && on_truthy(on_eq(f_tc_shallow((const Value[]){v_l}), on_str("dec"))))) && on_truthy(on_eq(f_tc_shallow((const Value[]){v_r}), on_str("dec")))))) {
  return on_str("dec");
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("-"))) || on_truthy(on_eq(v_op, on_str("*")))))) {
  return on_str("int");
  } else {
  return on_str("bool");
  }
  }
  }
  }
  }
  else {
  return on_str("any");
  }
  }
  return on_unit();
}
Value f_tc_collect_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_acc;
  } else {
  return f_tc_collect_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_acc})});
  }
  return on_unit();
}
Value f_tc_collect(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"nm", "ty", "rhs"}, (Value[]){v_nm, f_tc_shallow((const Value[]){v_e}), v_e}, 3))});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"nm", "ty", "rhs"}, (Value[]){v_nm, f_tc_shallow((const Value[]){v_e}), v_e}, 3))});
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_fbody = on_payload(_m, 2);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), v_acc});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){v_eb, on_int(0), f_tc_collect((const Value[]){v_tb, on_int(0), v_acc})})});
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){v_wb, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_collect_arms((const Value[]){v_arms, on_int(0), v_acc})});
  }
  else {
  return f_tc_collect((const Value[]){v_body, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_tc_refine(const Value *argv) {
  (void)argv;
  Value v_pairs = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_base = argv[3];
  Value v_fnrets = argv[4];
  if (on_truthy(on_ge(v_i, on_len(v_pairs)))) {
  return v_acc;
  } else {
  Value v_en = on_index(v_pairs, v_i);
  if (on_truthy(on_eq(on_field(v_en, "ty"), on_str("any")))) {
  return f_tc_refine((const Value[]){v_pairs, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"nm", "ty", "rhs"}, (Value[]){on_field(v_en, "nm"), f_tc_etype((const Value[]){on_field(v_en, "rhs"), v_base, v_fnrets}), on_field(v_en, "rhs")}, 3)), v_base, v_fnrets});
  } else {
  return f_tc_refine((const Value[]){v_pairs, on_add(v_i, on_int(1)), on_append(v_acc, v_en), v_base, v_fnrets});
  }
  }
  return on_unit();
}
Value f_tc_vtype(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_pairs = argv[1];
  Value v_i = argv[2];
  Value v_sofar = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_pairs)))) {
  if (on_truthy(on_eq(v_sofar, on_str("")))) {
  return on_str("any");
  } else {
  return v_sofar;
  }
  } else {
  if (on_truthy(on_eq(on_field(on_index(v_pairs, v_i), "nm"), v_nm))) {
  if (on_truthy(on_eq(v_sofar, on_str("")))) {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, on_add(v_i, on_int(1)), on_field(on_index(v_pairs, v_i), "ty")});
  } else {
  if (on_truthy(on_eq(v_sofar, on_field(on_index(v_pairs, v_i), "ty")))) {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, on_add(v_i, on_int(1)), v_sofar});
  } else {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, on_add(v_i, on_int(1)), on_str("any")});
  }
  }
  } else {
  return f_tc_vtype((const Value[]){v_nm, v_pairs, on_add(v_i, on_int(1)), v_sofar});
  }
  }
  return on_unit();
}
Value f_tc_fnret_lookup(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_fnrets = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_fnrets)))) {
  return on_str("any");
  } else {
  if (on_truthy(on_eq(on_field(on_index(v_fnrets, v_i), "nm"), v_nm))) {
  return on_field(on_index(v_fnrets, v_i), "ty");
  } else {
  return f_tc_fnret_lookup((const Value[]){v_nm, v_fnrets, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_tc_agree(const Value *argv) {
  (void)argv;
  Value v_types = argv[0];
  Value v_i = argv[1];
  Value v_sofar = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_types)))) {
  if (on_truthy(on_eq(v_sofar, on_str("")))) {
  return on_str("any");
  } else {
  return v_sofar;
  }
  } else {
  if (on_truthy(on_eq(on_index(v_types, v_i), on_str("any")))) {
  return on_str("any");
  } else {
  if (on_truthy(on_eq(v_sofar, on_str("")))) {
  return f_tc_agree((const Value[]){v_types, on_add(v_i, on_int(1)), on_index(v_types, v_i)});
  } else {
  if (on_truthy(on_eq(v_sofar, on_index(v_types, v_i)))) {
  return f_tc_agree((const Value[]){v_types, on_add(v_i, on_int(1)), v_sofar});
  } else {
  return on_str("any");
  }
  }
  }
  }
  return on_unit();
}
Value f_tc_rets_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_pairs = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_acc;
  } else {
  return f_tc_rets_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_acc, v_pairs}), v_pairs});
  }
  return on_unit();
}
Value f_tc_rets(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  Value v_pairs = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, f_tc_etype((const Value[]){v_e, v_pairs, on_list(0, 0)})), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){v_eb, on_int(0), f_tc_rets((const Value[]){v_tb, on_int(0), v_acc, v_pairs}), v_pairs}), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){v_wb, on_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){v_bd, on_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){v_bd, on_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){v_bd, on_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets((const Value[]){v_bd, on_int(0), v_acc, v_pairs}), v_pairs});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), f_tc_rets_arms((const Value[]){v_arms, on_int(0), v_acc, v_pairs}), v_pairs});
  }
  else {
  return f_tc_rets((const Value[]){v_body, on_add(v_i, on_int(1)), v_acc, v_pairs});
  }
  }
  }
  return on_unit();
}
Value f_tc_fnret(const Value *argv) {
  (void)argv;
  Value v_fbody = argv[0];
  Value v_p = f_tc_collect((const Value[]){v_fbody, on_int(0), on_list(0, 0)});
  return f_tc_agree((const Value[]){f_tc_rets((const Value[]){v_fbody, on_int(0), on_list(0, 0), v_p}), on_int(0), on_str("")});
  return on_unit();
}
Value f_tc_fnrets(const Value *argv) {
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
    Value v_fbody = on_payload(_m, 2);
  return f_tc_fnrets((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"nm", "ty"}, (Value[]){v_fname, f_tc_fnret((const Value[]){v_fbody})}, 2))});
  }
  else {
  return f_tc_fnrets((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_tc_etype(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_pairs = argv[1];
  Value v_fnrets = argv[2];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "IntLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_str("int");
  }
  else if (strcmp(on_enum_tag(_m), "DecLit") == 0) {
    Value v_v = on_payload(_m, 0);
  return on_str("dec");
  }
  else if (strcmp(on_enum_tag(_m), "StrLit") == 0) {
    Value v_sv = on_payload(_m, 0);
  return on_str("str");
  }
  else if (strcmp(on_enum_tag(_m), "BoolLit") == 0) {
    Value v_bv = on_payload(_m, 0);
  return on_str("bool");
  }
  else if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_nm = on_payload(_m, 0);
  return f_tc_vtype((const Value[]){v_nm, v_pairs, on_int(0), on_str("")});
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
  Value v_bt = f_tc_btype((const Value[]){v_nm});
  if (on_truthy(on_ne(v_bt, on_str("any")))) {
  return v_bt;
  } else {
  return f_tc_fnret_lookup((const Value[]){v_nm, v_fnrets, on_int(0)});
  }
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_tc_recstr_e((const Value[]){v_rfn, v_fvals, on_int(0), on_str("rec:|"), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_tc_listty((const Value[]){v_elems});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = on_payload(_m, 0);
    Value v_vx = on_payload(_m, 1);
  return on_str("map");
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
  return f_tc_list_elem((const Value[]){f_tc_etype((const Value[]){v_cont, v_pairs, v_fnrets})});
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
  return f_tc_rec_ftype((const Value[]){f_tc_etype((const Value[]){v_rec, v_pairs, v_fnrets}), v_fname});
  }
  else if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
  if (on_truthy(on_eq(v_op, on_str("+")))) {
  if (on_truthy(on_bool(on_truthy(on_eq(f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets}), on_str("int"))) && on_truthy(on_eq(f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets}), on_str("int")))))) {
  return on_str("int");
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets}), on_str("dec"))) && on_truthy(on_eq(f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets}), on_str("dec")))))) {
  return on_str("dec");
  } else {
  return on_str("any");
  }
  }
  } else {
  if (on_truthy(on_eq(v_op, on_str("/")))) {
  return on_str("dec");
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("-"))) || on_truthy(on_eq(v_op, on_str("*"))))) && on_truthy(on_eq(f_tc_etype((const Value[]){v_l, v_pairs, v_fnrets}), on_str("dec"))))) && on_truthy(on_eq(f_tc_etype((const Value[]){v_r, v_pairs, v_fnrets}), on_str("dec")))))) {
  return on_str("dec");
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("-"))) || on_truthy(on_eq(v_op, on_str("*")))))) {
  return on_str("int");
  } else {
  return on_str("bool");
  }
  }
  }
  }
  }
  else {
  return on_str("any");
  }
  }
  return on_unit();
}
Value f_tc_at(const Value *argv) {
  (void)argv;
  Value v_ln = argv[0];
  Value v_msg = argv[1];
  if (on_truthy(on_eq(v_msg, on_str("")))) {
  return on_str("");
  } else {
  if (on_truthy(on_eq(v_ln, on_int(0)))) {
  return v_msg;
  } else {
  return on_add(on_add(on_add(on_str("line "), f_int_to_str((const Value[]){v_ln})), on_str(": ")), v_msg);
  }
  }
  return on_unit();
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
  if (on_truthy(on_eq(v_op, on_str("/")))) {
  if (on_truthy(on_bool(on_truthy(on_ne(v_tl, on_str("dec"))) && on_truthy(on_ne(v_tl, on_str("any")))))) {
  return on_add(on_str("type error: division '/' needs decimals, got "), f_tc_disp((const Value[]){v_tl}));
  } else {
  if (on_truthy(on_bool(on_truthy(on_ne(v_tr, on_str("dec"))) && on_truthy(on_ne(v_tr, on_str("any")))))) {
  return on_add(on_str("type error: division '/' needs decimals, got "), f_tc_disp((const Value[]){v_tr}));
  } else {
  return on_str("");
  }
  }
  } else {
  if (on_truthy(on_bool(on_truthy(on_eq(v_op, on_str("-"))) || on_truthy(on_eq(v_op, on_str("*")))))) {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_ne(v_tl, on_str("int"))) && on_truthy(on_ne(v_tl, on_str("dec"))))) && on_truthy(on_ne(v_tl, on_str("any")))))) {
  return on_add(on_add(on_add(on_str("type error: arithmetic '"), v_op), on_str("' needs numbers, got ")), f_tc_disp((const Value[]){v_tl}));
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_ne(v_tr, on_str("int"))) && on_truthy(on_ne(v_tr, on_str("dec"))))) && on_truthy(on_ne(v_tr, on_str("any")))))) {
  return on_add(on_add(on_add(on_str("type error: arithmetic '"), v_op), on_str("' needs numbers, got ")), f_tc_disp((const Value[]){v_tr}));
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_ne(v_tl, on_str("any"))) && on_truthy(on_ne(v_tr, on_str("any"))))) && on_truthy(on_ne(v_tl, v_tr))))) {
  return on_add(on_add(on_add(on_add(on_add(on_str("type error: arithmetic '"), v_op), on_str("' mixes ")), f_tc_disp((const Value[]){v_tl})), on_str(" and ")), f_tc_disp((const Value[]){v_tr}));
  } else {
  return on_str("");
  }
  }
  }
  } else {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_op, on_str(">"))) || on_truthy(on_eq(v_op, on_str("<"))))) || on_truthy(on_eq(v_op, on_str(">="))))) || on_truthy(on_eq(v_op, on_str("<=")))))) {
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_tl, on_str("int"))) || on_truthy(on_eq(v_tl, on_str("str"))))) || on_truthy(on_eq(v_tl, on_str("bool"))))) || on_truthy(on_eq(v_tl, on_str("dec"))))) && on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_tr, on_str("int"))) || on_truthy(on_eq(v_tr, on_str("str"))))) || on_truthy(on_eq(v_tr, on_str("bool"))))) || on_truthy(on_eq(v_tr, on_str("dec"))))))) && on_truthy(on_ne(v_tl, v_tr))))) {
  return on_add(on_add(on_add(on_str("type error: comparing "), f_tc_disp((const Value[]){v_tl})), on_str(" with ")), f_tc_disp((const Value[]){v_tr}));
  } else {
  return on_str("");
  }
  } else {
  return on_str("");
  }
  }
  }
  return on_unit();
}
Value f_tc_exprs(const Value *argv) {
  (void)argv;
  Value v_ar = argv[0];
  Value v_i = argv[1];
  Value v_pairs = argv[2];
  Value v_fnrets = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_ar)))) {
  return on_str("");
  } else {
  Value v_x = f_tc_expr((const Value[]){on_index(v_ar, v_i), v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_tc_exprs((const Value[]){v_ar, on_add(v_i, on_int(1)), v_pairs, v_fnrets});
  }
  }
  return on_unit();
}
Value f_tc_expr(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  Value v_pairs = argv[1];
  Value v_fnrets = argv[2];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Bin") == 0) {
    Value v_op = on_payload(_m, 0);
    Value v_l = on_payload(_m, 1);
    Value v_r = on_payload(_m, 2);
    Value v_ln = on_payload(_m, 3);
  Value v_a = f_tc_expr((const Value[]){v_l, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_a, on_str("")))) {
  return v_a;
  } else {
  Value v_b = f_tc_expr((const Value[]){v_r, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_b, on_str("")))) {
  return v_b;
  } else {
  return f_tc_at((const Value[]){v_ln, f_tc_bin((const Value[]){v_op, v_l, v_r, v_pairs, v_fnrets})});
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_t = f_tc_vtype((const Value[]){v_nm, v_pairs, on_int(0), on_str("")});
  if (on_truthy(on_ne(v_t, on_str("any")))) {
  return f_tc_at((const Value[]){v_ln, on_add(on_add(on_add(on_add(on_str("type error: calling '"), v_nm), on_str("', which is ")), f_tc_disp((const Value[]){v_t})), on_str(", not a function"))});
  } else {
  return f_tc_exprs((const Value[]){v_ar, on_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(on_enum_tag(_m), "IndexAcc") == 0) {
    Value v_cont = on_payload(_m, 0);
    Value v_idx = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_a = f_tc_expr((const Value[]){v_cont, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_a, on_str("")))) {
  return v_a;
  } else {
  Value v_b = f_tc_expr((const Value[]){v_idx, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_b, on_str("")))) {
  return v_b;
  } else {
  Value v_tc = f_tc_etype((const Value[]){v_cont, v_pairs, v_fnrets});
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_tc, on_str("any"))) || on_truthy(f_tc_islist((const Value[]){v_tc})))) || on_truthy(on_eq(v_tc, on_str("map")))))) {
  return on_str("");
  } else {
  return f_tc_at((const Value[]){v_ln, on_add(on_add(on_str("type error: indexing "), f_tc_disp((const Value[]){v_tc})), on_str(" (only lists and maps are indexable)"))});
  }
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "FieldAcc") == 0) {
    Value v_rec = on_payload(_m, 0);
    Value v_fname = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_a = f_tc_expr((const Value[]){v_rec, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_a, on_str("")))) {
  return v_a;
  } else {
  Value v_tr = f_tc_etype((const Value[]){v_rec, v_pairs, v_fnrets});
  if (on_truthy(on_eq(v_tr, on_str("any")))) {
  return on_str("");
  } else {
  if (on_truthy(f_tc_isrec((const Value[]){v_tr}))) {
  if (on_truthy(f_tc_rec_has((const Value[]){v_tr, v_fname}))) {
  return on_str("");
  } else {
  return f_tc_at((const Value[]){v_ln, on_add(on_add(on_str("type error: record has no field '"), v_fname), on_str("'"))});
  }
  } else {
  return f_tc_at((const Value[]){v_ln, on_add(on_add(on_add(on_str("type error: field access '."), v_fname), on_str("' on ")), f_tc_disp((const Value[]){v_tr}))});
  }
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_e2 = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return f_tc_expr((const Value[]){v_e2, v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "RecLit") == 0) {
    Value v_rfn = on_payload(_m, 0);
    Value v_fvals = on_payload(_m, 1);
  return f_tc_exprs((const Value[]){v_fvals, on_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "ListLit") == 0) {
    Value v_elems = on_payload(_m, 0);
  return f_tc_exprs((const Value[]){v_elems, on_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "MapLit") == 0) {
    Value v_kx = on_payload(_m, 0);
    Value v_vx = on_payload(_m, 1);
  Value v_a = f_tc_exprs((const Value[]){v_kx, on_int(0), v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_a, on_str("")))) {
  return v_a;
  } else {
  return f_tc_exprs((const Value[]){v_vx, on_int(0), v_pairs, v_fnrets});
  }
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_tc_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_pairs = argv[2];
  Value v_fnrets = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_str("");
  } else {
  Value v_x = f_tc_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_tc_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), v_pairs, v_fnrets});
  }
  }
  return on_unit();
}
Value f_tc_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_pairs = argv[2];
  Value v_fnrets = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_str("");
  } else {
  Value v_here = f_tc_stmt((const Value[]){on_index(v_body, v_i), v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_here, on_str("")))) {
  return v_here;
  } else {
  return f_tc_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_pairs, v_fnrets});
  }
  }
  return on_unit();
}
Value f_tc_scope(const Value *argv) {
  (void)argv;
  Value v_fbody = argv[0];
  Value v_fnrets = argv[1];
  Value v_p1 = f_tc_collect((const Value[]){v_fbody, on_int(0), on_list(0, 0)});
  return f_tc_stmts((const Value[]){v_fbody, on_int(0), f_tc_refine((const Value[]){v_p1, on_int(0), on_list(0, 0), v_p1, v_fnrets}), v_fnrets});
  return on_unit();
}
Value f_tc_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_pairs = argv[1];
  Value v_fnrets = argv[2];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_tc_expr((const Value[]){v_e, v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_tc_expr((const Value[]){v_e, v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Ret") == 0) {
    Value v_e = on_payload(_m, 0);
  return f_tc_expr((const Value[]){v_e, v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Call") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_ar = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_t = f_tc_vtype((const Value[]){v_nm, v_pairs, on_int(0), on_str("")});
  if (on_truthy(on_ne(v_t, on_str("any")))) {
  return f_tc_at((const Value[]){v_ln, on_add(on_add(on_add(on_add(on_str("type error: calling '"), v_nm), on_str("', which is ")), f_tc_disp((const Value[]){v_t})), on_str(", not a function"))});
  } else {
  return f_tc_exprs((const Value[]){v_ar, on_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  Value v_x = f_tc_expr((const Value[]){v_c, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  Value v_y = f_tc_stmts((const Value[]){v_tb, on_int(0), v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_y, on_str("")))) {
  return v_y;
  } else {
  return f_tc_stmts((const Value[]){v_eb, on_int(0), v_pairs, v_fnrets});
  }
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  Value v_x = f_tc_expr((const Value[]){v_c, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_tc_stmts((const Value[]){v_wb, on_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_stmts((const Value[]){v_bd, on_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_stmts((const Value[]){v_bd, on_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_tc_stmts((const Value[]){v_bd, on_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_tc_stmts((const Value[]){v_bd, on_int(0), v_pairs, v_fnrets});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  Value v_x = f_tc_expr((const Value[]){v_scrut, v_pairs, v_fnrets});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_tc_arms((const Value[]){v_arms, on_int(0), v_pairs, v_fnrets});
  }
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_fbody = on_payload(_m, 2);
  return f_tc_scope((const Value[]){v_fbody, v_fnrets});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_typecheck(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  Value v_fr = f_tc_fnrets((const Value[]){v_ss, on_int(0), on_list(0, 0)});
  return f_tc_scope((const Value[]){v_ss, v_fr});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_ex_typemap(const Value *argv) {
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
  return f_ex_typemap((const Value[]){v_ss, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"tn", "vs"}, (Value[]){v_tname, v_vnames}, 2))});
  }
  else {
  return f_ex_typemap((const Value[]){v_ss, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_ex_variants(const Value *argv) {
  (void)argv;
  Value v_tn = argv[0];
  Value v_tmap = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_tmap)))) {
  return on_list(0, 0);
  } else {
  if (on_truthy(on_eq(on_field(on_index(v_tmap, v_i), "tn"), v_tn))) {
  return on_field(on_index(v_tmap, v_i), "vs");
  } else {
  return f_ex_variants((const Value[]){v_tn, v_tmap, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_ex_extract_ty(const Value *argv) {
  (void)argv;
  Value v_e = argv[0];
  { Value _m = v_e;
  if (strcmp(on_enum_tag(_m), "Extract") == 0) {
    Value v_ty = on_payload(_m, 0);
    Value v_inner = on_payload(_m, 1);
    Value v_conf = on_payload(_m, 2);
  return v_ty;
  }
  else {
  return on_str("*");
  }
  }
  return on_unit();
}
Value f_ex_binds_arms(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return v_acc;
  } else {
  return f_ex_binds_arms((const Value[]){v_arms, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_acc})});
  }
  return on_unit();
}
Value f_ex_binds(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_acc = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return v_acc;
  } else {
  { Value _m = on_index(v_body, v_i);
  if (strcmp(on_enum_tag(_m), "Let") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"nm", "ty"}, (Value[]){v_nm, f_ex_extract_ty((const Value[]){v_e})}, 2))});
  }
  else if (strcmp(on_enum_tag(_m), "Asgn") == 0) {
    Value v_nm = on_payload(_m, 0);
    Value v_e = on_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), on_append(v_acc, on_rec((const char*[]){"nm", "ty"}, (Value[]){v_nm, f_ex_extract_ty((const Value[]){v_e})}, 2))});
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){v_eb, on_int(0), f_ex_binds((const Value[]){v_tb, on_int(0), v_acc})})});
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){v_wb, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds((const Value[]){v_bd, on_int(0), v_acc})});
  }
  else if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), f_ex_binds_arms((const Value[]){v_arms, on_int(0), v_acc})});
  }
  else {
  return f_ex_binds((const Value[]){v_body, on_add(v_i, on_int(1)), v_acc});
  }
  }
  }
  return on_unit();
}
Value f_ex_vtype(const Value *argv) {
  (void)argv;
  Value v_nm = argv[0];
  Value v_binds = argv[1];
  Value v_i = argv[2];
  Value v_sofar = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_binds)))) {
  return v_sofar;
  } else {
  if (on_truthy(on_eq(on_field(on_index(v_binds, v_i), "nm"), v_nm))) {
  if (on_truthy(on_eq(on_field(on_index(v_binds, v_i), "ty"), on_str("*")))) {
  return f_ex_vtype((const Value[]){v_nm, v_binds, on_add(v_i, on_int(1)), on_str("*")});
  } else {
  if (on_truthy(on_eq(v_sofar, on_str("")))) {
  return f_ex_vtype((const Value[]){v_nm, v_binds, on_add(v_i, on_int(1)), on_field(on_index(v_binds, v_i), "ty")});
  } else {
  if (on_truthy(on_eq(v_sofar, on_field(on_index(v_binds, v_i), "ty")))) {
  return f_ex_vtype((const Value[]){v_nm, v_binds, on_add(v_i, on_int(1)), v_sofar});
  } else {
  return f_ex_vtype((const Value[]){v_nm, v_binds, on_add(v_i, on_int(1)), on_str("*")});
  }
  }
  }
  } else {
  return f_ex_vtype((const Value[]){v_nm, v_binds, on_add(v_i, on_int(1)), v_sofar});
  }
  }
  return on_unit();
}
Value f_ex_has_wild(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_bool(0);
  } else {
  if (on_truthy(on_eq(on_field(on_index(v_arms, v_i), "pname"), on_str("_")))) {
  return on_bool(1);
  } else {
  return f_ex_has_wild((const Value[]){v_arms, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_ex_arm_has(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_v = argv[1];
  Value v_i = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_bool(0);
  } else {
  if (on_truthy(on_eq(on_field(on_index(v_arms, v_i), "pname"), v_v))) {
  return on_bool(1);
  } else {
  return f_ex_arm_has((const Value[]){v_arms, v_v, on_add(v_i, on_int(1))});
  }
  }
  return on_unit();
}
Value f_ex_first_missing(const Value *argv) {
  (void)argv;
  Value v_variants = argv[0];
  Value v_i = argv[1];
  Value v_arms = argv[2];
  if (on_truthy(on_ge(v_i, on_len(v_variants)))) {
  return on_str("");
  } else {
  if (on_truthy(f_ex_arm_has((const Value[]){v_arms, on_index(v_variants, v_i), on_int(0)}))) {
  return f_ex_first_missing((const Value[]){v_variants, on_add(v_i, on_int(1)), v_arms});
  } else {
  return on_index(v_variants, v_i);
  }
  }
  return on_unit();
}
Value f_ex_match(const Value *argv) {
  (void)argv;
  Value v_scrut = argv[0];
  Value v_arms = argv[1];
  Value v_ln = argv[2];
  Value v_binds = argv[3];
  Value v_tmap = argv[4];
  { Value _m = v_scrut;
  if (strcmp(on_enum_tag(_m), "VarRef") == 0) {
    Value v_v = on_payload(_m, 0);
  Value v_t = f_ex_vtype((const Value[]){v_v, v_binds, on_int(0), on_str("")});
  if (on_truthy(on_bool(on_truthy(on_eq(v_t, on_str(""))) || on_truthy(on_eq(v_t, on_str("*")))))) {
  return on_str("");
  } else {
  Value v_variants = f_ex_variants((const Value[]){v_t, v_tmap, on_int(0)});
  if (on_truthy(on_bool(on_truthy(on_eq(on_len(v_variants), on_int(0))) || on_truthy(f_ex_has_wild((const Value[]){v_arms, on_int(0)}))))) {
  return on_str("");
  } else {
  Value v_miss = f_ex_first_missing((const Value[]){v_variants, on_int(0), v_arms});
  if (on_truthy(on_eq(v_miss, on_str("")))) {
  return on_str("");
  } else {
  return on_add(on_add(on_add(on_add(on_add(on_add(on_str("line "), f_int_to_str((const Value[]){v_ln})), on_str(": non-exhaustive match on '")), v_t), on_str("' — no arm for '")), v_miss), on_str("' (add it, or a '_' arm)"));
  }
  }
  }
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_ex_arms_walk(const Value *argv) {
  (void)argv;
  Value v_arms = argv[0];
  Value v_i = argv[1];
  Value v_binds = argv[2];
  Value v_tmap = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_arms)))) {
  return on_str("");
  } else {
  Value v_x = f_ex_stmts((const Value[]){on_field(on_index(v_arms, v_i), "body"), on_int(0), v_binds, v_tmap});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_ex_arms_walk((const Value[]){v_arms, on_add(v_i, on_int(1)), v_binds, v_tmap});
  }
  }
  return on_unit();
}
Value f_ex_stmt(const Value *argv) {
  (void)argv;
  Value v_nd = argv[0];
  Value v_binds = argv[1];
  Value v_tmap = argv[2];
  { Value _m = v_nd;
  if (strcmp(on_enum_tag(_m), "Match") == 0) {
    Value v_scrut = on_payload(_m, 0);
    Value v_arms = on_payload(_m, 1);
    Value v_ln = on_payload(_m, 2);
  Value v_m = f_ex_match((const Value[]){v_scrut, v_arms, v_ln, v_binds, v_tmap});
  if (on_truthy(on_ne(v_m, on_str("")))) {
  return v_m;
  } else {
  return f_ex_arms_walk((const Value[]){v_arms, on_int(0), v_binds, v_tmap});
  }
  }
  else if (strcmp(on_enum_tag(_m), "If") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_tb = on_payload(_m, 1);
    Value v_eb = on_payload(_m, 2);
  Value v_x = f_ex_stmts((const Value[]){v_tb, on_int(0), v_binds, v_tmap});
  if (on_truthy(on_ne(v_x, on_str("")))) {
  return v_x;
  } else {
  return f_ex_stmts((const Value[]){v_eb, on_int(0), v_binds, v_tmap});
  }
  }
  else if (strcmp(on_enum_tag(_m), "While") == 0) {
    Value v_c = on_payload(_m, 0);
    Value v_wb = on_payload(_m, 1);
  return f_ex_stmts((const Value[]){v_wb, on_int(0), v_binds, v_tmap});
  }
  else if (strcmp(on_enum_tag(_m), "Quar") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_ex_stmts((const Value[]){v_bd, on_int(0), v_binds, v_tmap});
  }
  else if (strcmp(on_enum_tag(_m), "Priv") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_ex_stmts((const Value[]){v_bd, on_int(0), v_binds, v_tmap});
  }
  else if (strcmp(on_enum_tag(_m), "Commit") == 0) {
    Value v_bd = on_payload(_m, 0);
  return f_ex_stmts((const Value[]){v_bd, on_int(0), v_binds, v_tmap});
  }
  else if (strcmp(on_enum_tag(_m), "Using") == 0) {
    Value v_caps = on_payload(_m, 0);
    Value v_bd = on_payload(_m, 1);
  return f_ex_stmts((const Value[]){v_bd, on_int(0), v_binds, v_tmap});
  }
  else if (strcmp(on_enum_tag(_m), "FnDef") == 0) {
    Value v_fname = on_payload(_m, 0);
    Value v_ps = on_payload(_m, 1);
    Value v_fbody = on_payload(_m, 2);
  return f_ex_scope((const Value[]){v_fbody, v_tmap});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_ex_stmts(const Value *argv) {
  (void)argv;
  Value v_body = argv[0];
  Value v_i = argv[1];
  Value v_binds = argv[2];
  Value v_tmap = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_body)))) {
  return on_str("");
  } else {
  Value v_here = f_ex_stmt((const Value[]){on_index(v_body, v_i), v_binds, v_tmap});
  if (on_truthy(on_ne(v_here, on_str("")))) {
  return v_here;
  } else {
  return f_ex_stmts((const Value[]){v_body, on_add(v_i, on_int(1)), v_binds, v_tmap});
  }
  }
  return on_unit();
}
Value f_ex_scope(const Value *argv) {
  (void)argv;
  Value v_fbody = argv[0];
  Value v_tmap = argv[1];
  return f_ex_stmts((const Value[]){v_fbody, on_int(0), f_ex_binds((const Value[]){v_fbody, on_int(0), on_list(0, 0)}), v_tmap});
  return on_unit();
}
Value f_exhaustive(const Value *argv) {
  (void)argv;
  Value v_tree = argv[0];
  { Value _m = v_tree;
  if (strcmp(on_enum_tag(_m), "Prog") == 0) {
    Value v_ss = on_payload(_m, 0);
  return f_ex_scope((const Value[]){v_ss, f_ex_typemap((const Value[]){v_ss, on_int(0), on_list(0, 0)})});
  }
  else {
  return on_str("");
  }
  }
  return on_unit();
}
Value f_pg_punct(const Value *argv) {
  (void)argv;
  Value v_c = argv[0];
  return on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_c, on_str("("))) || on_truthy(on_eq(v_c, on_str(")"))))) || on_truthy(on_eq(v_c, on_str("{"))))) || on_truthy(on_eq(v_c, on_str("}"))))) || on_truthy(on_eq(v_c, on_str("["))))) || on_truthy(on_eq(v_c, on_str("]"))))) || on_truthy(on_eq(v_c, on_str(","))))) || on_truthy(on_eq(v_c, on_str(":"))))) || on_truthy(on_eq(v_c, on_str("."))))) || on_truthy(on_eq(v_c, on_str("|"))))) || on_truthy(on_eq(v_c, on_str("="))))) || on_truthy(on_eq(v_c, on_str("<"))))) || on_truthy(on_eq(v_c, on_str(">"))))) || on_truthy(on_eq(v_c, on_str("+"))))) || on_truthy(on_eq(v_c, on_str("-"))))) || on_truthy(on_eq(v_c, on_str("*"))))) || on_truthy(on_eq(v_c, on_str("/"))))) || on_truthy(on_eq(v_c, on_str("!"))));
  return on_unit();
}
Value f_pg_str(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  if (on_truthy(on_ge(v_i, on_len(v_s)))) {
  return on_sub(on_int(0), on_int(1));
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (on_truthy(on_eq(v_c, on_str("\"")))) {
  return on_add(v_i, on_int(1));
  } else {
  if (on_truthy(on_eq(v_c, on_str("\\")))) {
  return f_pg_str((const Value[]){v_s, on_add(v_i, on_int(2))});
  } else {
  return f_pg_str((const Value[]){v_s, on_add(v_i, on_int(1))});
  }
  }
  }
  return on_unit();
}
Value f_pg_count_nl(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_e = argv[2];
  Value v_n = argv[3];
  if (on_truthy(on_ge(v_i, v_e))) {
  return v_n;
  } else {
  if (on_truthy(on_eq(f_char_at((const Value[]){v_s, v_i}), on_str("\n")))) {
  return f_pg_count_nl((const Value[]){v_s, on_add(v_i, on_int(1)), v_e, on_add(v_n, on_int(1))});
  } else {
  return f_pg_count_nl((const Value[]){v_s, on_add(v_i, on_int(1)), v_e, v_n});
  }
  }
  return on_unit();
}
Value f_pg_at(const Value *argv) {
  (void)argv;
  Value v_ln = argv[0];
  Value v_msg = argv[1];
  return on_add(on_add(on_add(on_str("line "), f_int_to_str((const Value[]){v_ln})), on_str(": ")), v_msg);
  return on_unit();
}
Value f_pg_scan(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  Value v_i = argv[1];
  Value v_cb = argv[2];
  Value v_cp = argv[3];
  Value v_cs = argv[4];
  Value v_ln = argv[5];
  if (on_truthy(on_ge(v_i, on_len(v_s)))) {
  if (on_truthy(on_gt(v_cb, on_int(0)))) {
  return on_str("unclosed '{'");
  } else {
  if (on_truthy(on_gt(v_cp, on_int(0)))) {
  return on_str("unclosed '('");
  } else {
  if (on_truthy(on_gt(v_cs, on_int(0)))) {
  return on_str("unclosed '['");
  } else {
  return on_str("");
  }
  }
  }
  } else {
  Value v_c = f_char_at((const Value[]){v_s, v_i});
  if (on_truthy(on_eq(v_c, on_str("\n")))) {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, v_cp, v_cs, on_add(v_ln, on_int(1))});
  } else {
  if (on_truthy(on_eq(v_c, on_str("#")))) {
  return f_pg_scan((const Value[]){v_s, f_scan_while((const Value[]){v_s, v_i, on_fn("is_not_newline", (void*)f_is_not_newline)}), v_cb, v_cp, v_cs, v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("\"")))) {
  Value v_e = f_pg_str((const Value[]){v_s, on_add(v_i, on_int(1))});
  if (on_truthy(on_lt(v_e, on_int(0)))) {
  return f_pg_at((const Value[]){v_ln, on_str("unterminated string literal")});
  } else {
  return f_pg_scan((const Value[]){v_s, v_e, v_cb, v_cp, v_cs, f_pg_count_nl((const Value[]){v_s, v_i, v_e, v_ln})});
  }
  } else {
  if (on_truthy(on_bool(on_truthy(f_is_alnum((const Value[]){v_c})) || on_truthy(f_is_space((const Value[]){v_c}))))) {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, v_cp, v_cs, v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("{")))) {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), on_add(v_cb, on_int(1)), v_cp, v_cs, v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("}")))) {
  if (on_truthy(on_eq(v_cb, on_int(0)))) {
  return f_pg_at((const Value[]){v_ln, on_str("unmatched '}'")});
  } else {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), on_sub(v_cb, on_int(1)), v_cp, v_cs, v_ln});
  }
  } else {
  if (on_truthy(on_eq(v_c, on_str("(")))) {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, on_add(v_cp, on_int(1)), v_cs, v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str(")")))) {
  if (on_truthy(on_eq(v_cp, on_int(0)))) {
  return f_pg_at((const Value[]){v_ln, on_str("unmatched ')'")});
  } else {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, on_sub(v_cp, on_int(1)), v_cs, v_ln});
  }
  } else {
  if (on_truthy(on_eq(v_c, on_str("[")))) {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, v_cp, on_add(v_cs, on_int(1)), v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("]")))) {
  if (on_truthy(on_eq(v_cs, on_int(0)))) {
  return f_pg_at((const Value[]){v_ln, on_str("unmatched ']'")});
  } else {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, v_cp, on_sub(v_cs, on_int(1)), v_ln});
  }
  } else {
  if (on_truthy(f_pg_punct((const Value[]){v_c}))) {
  return f_pg_scan((const Value[]){v_s, on_add(v_i, on_int(1)), v_cb, v_cp, v_cs, v_ln});
  } else {
  return f_pg_at((const Value[]){v_ln, on_add(on_add(on_str("unexpected character '"), v_c), on_str("'"))});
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
Value f_parse_gate(const Value *argv) {
  (void)argv;
  Value v_s = argv[0];
  return f_pg_scan((const Value[]){v_s, on_int(0), on_int(0), on_int(0), on_int(0), on_int(1)});
  return on_unit();
}
Value f_wf_line(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  Value v_nm = argv[1];
  Value v_i = argv[2];
  Value v_ln = argv[3];
  if (on_truthy(on_ge(v_i, on_len(v_src)))) {
  return on_int(0);
  } else {
  Value v_c = f_char_at((const Value[]){v_src, v_i});
  if (on_truthy(on_eq(v_c, on_str("\n")))) {
  return f_wf_line((const Value[]){v_src, v_nm, on_add(v_i, on_int(1)), on_add(v_ln, on_int(1))});
  } else {
  if (on_truthy(on_eq(v_c, on_str("#")))) {
  return f_wf_line((const Value[]){v_src, v_nm, f_scan_while((const Value[]){v_src, v_i, on_fn("is_not_newline", (void*)f_is_not_newline)}), v_ln});
  } else {
  if (on_truthy(on_eq(v_c, on_str("\"")))) {
  Value v_e = f_pg_str((const Value[]){v_src, on_add(v_i, on_int(1))});
  if (on_truthy(on_lt(v_e, on_int(0)))) {
  return on_int(0);
  } else {
  return f_wf_line((const Value[]){v_src, v_nm, v_e, f_pg_count_nl((const Value[]){v_src, v_i, v_e, v_ln})});
  }
  } else {
  if (on_truthy(f_is_alpha((const Value[]){v_c}))) {
  Value v_e = f_scan_while((const Value[]){v_src, v_i, on_fn("is_alnum", (void*)f_is_alnum)});
  if (on_truthy(on_eq(on_substring(v_src, v_i, v_e), v_nm))) {
  return v_ln;
  } else {
  return f_wf_line((const Value[]){v_src, v_nm, v_e, v_ln});
  }
  } else {
  if (on_truthy(f_is_digit((const Value[]){v_c}))) {
  return f_wf_line((const Value[]){v_src, v_nm, f_scan_while((const Value[]){v_src, v_i, on_fn("is_digit", (void*)f_is_digit)}), v_ln});
  } else {
  return f_wf_line((const Value[]){v_src, v_nm, on_add(v_i, on_int(1)), v_ln});
  }
  }
  }
  }
  }
  }
  return on_unit();
}
Value f_wf_qname(const Value *argv) {
  (void)argv;
  Value v_msg = argv[0];
  Value v_prefix = argv[1];
  Value v_rest = on_substring(v_msg, on_len(v_prefix), on_len(v_msg));
  return on_substring(v_rest, on_int(0), on_index_of(v_rest, on_str("'")));
  return on_unit();
}
Value f_wf_with_line(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  Value v_nm = argv[1];
  Value v_msg = argv[2];
  Value v_ln = f_wf_line((const Value[]){v_src, v_nm, on_int(0), on_int(1)});
  if (on_truthy(on_eq(v_ln, on_int(0)))) {
  return v_msg;
  } else {
  return on_add(on_add(on_add(on_str("line "), f_int_to_str((const Value[]){v_ln})), on_str(": ")), v_msg);
  }
  return on_unit();
}
Value f_wf_locate(const Value *argv) {
  (void)argv;
  Value v_src = argv[0];
  Value v_msg = argv[1];
  if (on_truthy(on_starts_with(v_msg, on_str("undefined name '")))) {
  return f_wf_with_line((const Value[]){v_src, f_wf_qname((const Value[]){v_msg, on_str("undefined name '")}), v_msg});
  } else {
  if (on_truthy(on_starts_with(v_msg, on_str("call to undefined function '")))) {
  return f_wf_with_line((const Value[]){v_src, f_wf_qname((const Value[]){v_msg, on_str("call to undefined function '")}), v_msg});
  } else {
  return v_msg;
  }
  }
  return on_unit();
}
static void _on_top(void) {
  Value v_src = on_loadSource(on_str("input.wave"));
  Value v_pe = f_parse_gate((const Value[]){v_src});
  if (on_truthy(on_ne(v_pe, on_str("")))) {
  { Value _args[] = { on_add(on_str("PARSE ERROR: "), v_pe) };
    on_effect("emit", 1, _args); }
  } else {
  Value v_tree = on_enumv("Prog", (Value[]){f_resolve_all((const Value[]){v_src})}, 1);
  Value v_wf = f_wellformed((const Value[]){v_tree});
  if (on_truthy(on_ne(v_wf, on_str("")))) {
  { Value _args[] = { on_add(on_str("ILL-FORMED: "), f_wf_locate((const Value[]){v_src, v_wf})) };
    on_effect("emit", 1, _args); }
  } else {
  Value v_ty = f_typecheck((const Value[]){v_tree});
  if (on_truthy(on_ne(v_ty, on_str("")))) {
  { Value _args[] = { on_add(on_str("ILL-FORMED: "), f_wf_locate((const Value[]){v_src, v_ty})) };
    on_effect("emit", 1, _args); }
  } else {
  Value v_ex = f_exhaustive((const Value[]){v_tree});
  if (on_truthy(on_ne(v_ex, on_str("")))) {
  { Value _args[] = { on_add(on_str("ILL-FORMED: "), f_wf_locate((const Value[]){v_src, v_ex})) };
    on_effect("emit", 1, _args); }
  } else {
  Value v_result = f_check_program((const Value[]){v_tree});
  Value v_cbad = f_cost_check((const Value[]){v_tree});
  Value v_confbad = f_conf_check((const Value[]){v_tree});
  { Value _m = v_result;
  if (strcmp(on_enum_tag(_m), "St") == 0) {
    Value v_t = on_payload(_m, 0);
    Value v_c = on_payload(_m, 1);
    Value v_f = on_payload(_m, 2);
    Value v_r = on_payload(_m, 3);
    Value v_b = on_payload(_m, 4);
    Value v_bl = on_payload(_m, 5);
  if (on_truthy(on_bool(on_truthy(on_bool(on_truthy(on_eq(v_b, on_int(0))) && on_truthy(on_eq(v_cbad, on_int(0))))) && on_truthy(on_eq(v_confbad, on_int(0)))))) {
  { Value _args[] = { on_str("SAFE") };
    on_effect("emit", 1, _args); }
  } else {
  if (on_truthy(on_bool(on_truthy(on_gt(v_b, on_int(0))) && on_truthy(on_ne(v_bl, on_int(0)))))) {
  { Value _args[] = { on_add(on_add(on_str("UNSAFE: line "), f_int_to_str((const Value[]){v_bl})), on_str(": tainted data reaches a sink or drives control flow — route it through extract<ClosedType> in a quarantined block first")) };
    on_effect("emit", 1, _args); }
  } else {
  { Value _args[] = { on_str("UNSAFE") };
    on_effect("emit", 1, _args); }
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
  on_trace_start();
  on_run_big_stack(_on_top);
  on_trace_end();
  return 0;
}
