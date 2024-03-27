// Copyright 2024 © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct_func_decs.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmattor <Quincy_Mattor@student.uml.edu>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 11:25:34 by qmattor           #+#    #+#             */
/*   Updated: 2024/03/26 23:05:19 by qmattor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "structs.h"

#ifndef __STRUCT_FUNC_DECS_H__
#define __STRUCT_FUNC_DECS_H__

// creation stuffs
t_file *create_file(t_func *f, t_global *g, char *c, t_file *n);
t_func *create_func(t_type *t, char *name, t_param_dec *p, t_stmt *stmts,
                    char is_ptype);
t_global *create_global(t_dec *d, t_expr *e);
t_expr *create_expr(e_expr kind, t_expr *left_expr, t_expr *right_expr,
                    char *var_name, t_expr *next_expr, e_operation o,
                    t_value *v);
t_param_dec *create_param_dec(t_dec *d, t_param_dec *n);
t_stmt *create_stmt(e_stmt k, t_dec *d, t_stmt *ie, t_expr *e, t_comma_sep *p,
                    t_expr *ne, t_stmt *b, t_stmt *eb, t_stmt *n, char *c);
t_value *create_value(e_valtype v, char *var_name, char *string_literal,
                      int int_lit, char char_literal, char boolean,
                      t_expr *arr_expr, t_comma_sep *arr_lit);
t_comma_sep *create_comma_sep_item(t_expr *item, t_comma_sep *next);
t_type *create_type(e_type t, t_expr *arr, t_type *ne);
t_dec *create_dec(t_type *t, char *vname);

// print stuffs
void print_file(t_file *file);
void print_func(t_func *func);
void print_global(t_global *global);
void print_expr(t_expr *expr);
void print_param_dec(t_param_dec *pdec);
void print_stmt(t_stmt *stmt, int indent);
// void print_print_args(t_print_args *pargs, size_t indent);
void print_value(t_value *val);
void print_comma_sep(t_comma_sep *cs);
void print_op(e_operation op);

t_stmt *last_ele(t_stmt *ele);
#endif
