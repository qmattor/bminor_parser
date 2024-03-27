// Copyright 2024 © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmattor <Quincy_Mattor@student.uml.edu>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 10:57:08 by qmattor           #+#    #+#             */
/*   Updated: 2024/03/26 23:05:09 by qmattor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Chris
// was
// here...
// 2024

#ifndef __STRUCTS_H__
#define __STRUCTS_H__

// order of definition is important here so don't wildly restucture things pls

typedef enum {
    T_INT,
    T_CHAR,
    T_BOOL,
    T_STRING,
    T_AUTO,
    T_ARRAY,
    T_VOID
} e_type;

typedef enum {
    VAL_VAR,
    VAL_STR_LIT,
    VAL_INT,
    VAL_BOOL,
    VAL_CHAR,
    VAL_ARR,
    VAL_ARR_LIT
} e_valtype;

typedef enum {
    STMT_COMMENT,
    STMT_DECL,
    STMT_ASMT,
    STMT_EXPR,
    STMT_IF_ELSE,
    STMT_FOR,
    STMT_WHILE,
    STMT_PRINT,
    STMT_RETURN,
    STMT_BLOCK,
    STMT_FOR_ASMT
} e_stmt;

typedef enum {
    OP_NOOP,
    OP_PLUS,
    OP_MINUS,
    OP_MULT,
    OP_DIV,
    OP_MOD,
    OP_EQUALEQUAL,
    OP_NEQUAL,
    OP_GT,
    OP_GTEQUAL,
    OP_LT,
    OP_LTEQUAL,
    OP_LOGICAL_AND,
    OP_LOGICAL_OR,
    OP_EXP,
    OP_LOGICAL_NOT
} e_operation;

typedef enum {
    EXPR_VAL,
    EXPR_OP,
    EXPR_UNARY,
    EXPR_PARENT,
    EXPR_INC,
    EXPR_DEC,
    EXPR_DEREF,
    EXPR_ASMT,
    EXPR_FCNT_CALL,
    EXPR_AR_DEREF
} e_expr;
struct s_expr;
struct s_comma_sep;
typedef struct s_value {
    e_valtype value_type;
    char *name;
    char *str_lit;
    int int_lit;
    char boolean;
    char char_lit;
    struct s_expr *arr_expr;
    struct s_comma_sep *arr_lit;
} t_value;

// for function calls, we're not using comma sep, even though they are
// we use left and set kind = EXPR_FCNT_CALL
typedef struct s_expr {
    e_expr kind;
    t_value *value;
    e_operation op;  // includes unary
    struct s_expr *left;
    struct s_expr *right;
    char *var;
    struct s_expr *next;
} t_expr;

typedef struct s_comma_sep {
    t_expr *item;
    struct s_comma_sep *next;
} t_comma_sep;

typedef struct s_type {
    e_type t;
    t_expr *array_expr;
    struct s_type *next;
} t_type;

typedef struct s_dec {
    t_type *type;
    char *var_name;
} t_dec;

typedef struct s_param_dec {
    t_dec *dec;
    struct s_param_dec *next;
} t_param_dec;

typedef struct s_global {
    t_dec *dec;
    t_expr *expr;
} t_global;

// needs work
typedef struct s_stmt {
    e_stmt kind;
    char *comment_text;
    t_dec *decl;
    struct s_stmt *init_stmt;
    t_expr *expr;
    t_expr *next_expr;
    struct s_stmt *body;
    struct s_stmt *else_body;
    struct s_stmt *next;
    t_comma_sep *pargs;
} t_stmt;

typedef struct s_func {
    char is_prototype;
    char *name;
    t_type *type;
    t_param_dec *params;
    t_stmt *statements;
} t_func;

typedef struct s_file {
    t_func *func;
    t_global *global;
    char *comment;
    struct s_file *next;
} t_file;

#endif
