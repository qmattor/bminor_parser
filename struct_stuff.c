// Copyright 2024 © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct_stuff.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmattor <Quincy_Mattor@student.uml.edu>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 16:46:06 by qmattor           #+#    #+#             */
/*   Updated: 2024/03/26 23:23:35 by qmattor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "struct_func_decs.h"

#pragma region struct_creation

/*
typedef struct s_type {
  e_type t;
  int *num;
  struct s_type *next;
} t_type;
*/

t_type *create_type(e_type t, t_expr *arr, t_type *ne) {
    t_type *tmp = malloc(sizeof(t_type));
    tmp->array_expr = arr;
    tmp->t = t;
    tmp->next = ne;
    return tmp;
}

/*
typedef struct s_param_dec {
  t_type type;
  struct s_param_dec *next;
} t_param_dec;
*/

t_param_dec *create_param_dec(t_dec *d, t_param_dec *n) {
    t_param_dec *tmp = malloc(sizeof(t_param_dec));
    tmp->dec = d;
    tmp->next = n;
    return tmp;
}

/*
typedef struct s_file {
  t_func *func;
  t_global *global;
  char *comment;
  struct s_file *next;
} t_file;
*/
t_file *create_file(t_func *f, t_global *g, char *c, t_file *n) {
    t_file *tmp = malloc(sizeof(t_file));
    tmp->func = f;
    tmp->global = g;
    tmp->comment = c;
    tmp->next = n;
    return tmp;
}

/*
typedef struct s_func {
  char is_prototype;
  t_type *type;
  t_param_dec *params;
  t_stmt *statements;
} t_func;
*/

t_func *create_func(t_type *t, char *name, t_param_dec *p, t_stmt *stmts,
                    char is_ptype) {
    t_func *tmp = malloc(sizeof(t_func));
    tmp->name = (name);
    tmp->is_prototype = is_ptype;
    tmp->type = t;
    tmp->params = p;
    tmp->statements = stmts;
    return tmp;
}

/*
typedef struct s_global {
  t_dec *dec;
  t_expr *expr;
} t_global;
*/

t_global *create_global(t_dec *d, t_expr *e) {
    t_global *tmp = malloc(sizeof(t_global));
    tmp->dec = d;
    tmp->expr = e;
    return tmp;
}

/*
typedef struct s_expr {
  e_expr kind;
  t_value *value;
  e_operation op; // includes unary
  struct s_expr *left;
  struct s_expr *right;
  char *var;
  struct s_expr *next;
  // t_comma_sep *params;
} t_expr;
*/
t_expr *create_expr(e_expr kind, t_expr *left_expr, t_expr *right_expr,
                    char *var_name, t_expr *next_expr, e_operation o,
                    t_value *v) {
    t_expr *tmp = malloc(sizeof(t_expr));
    tmp->kind = kind;
    tmp->left = left_expr;
    tmp->right = right_expr;
    tmp->var = var_name;
    tmp->next = next_expr;
    tmp->op = o;
    tmp->value = v;
    return tmp;
}

/*
typedef struct s_stmt {
  e_stmt kind;
  char *comment_text;
  t_dec *decl;
  t_expr *init_expr;
  t_expr *expr;
  t_expr *next_expr;
  struct s_stmt *body;
  struct s_stmt *else_body;
  struct s_stmt *next;
  t_comma_sep *pargs;
} t_stmt;
*/

t_stmt *create_stmt(e_stmt k, t_dec *d, t_stmt *ie, t_expr *e, t_comma_sep *p,
                    t_expr *ne, t_stmt *b, t_stmt *eb, t_stmt *n, char *c) {
    t_stmt *tmp = malloc(sizeof(t_stmt));
    tmp->kind = k;
    tmp->decl = d;
    tmp->init_stmt = ie;
    tmp->expr = e;
    tmp->pargs = p;
    tmp->next_expr = ne;
    tmp->body = b;
    tmp->else_body = eb;
    tmp->next = n;
    tmp->comment_text = c;
    return tmp;
}

/*
typedef struct s_comma_sep {
  t_expr *item;
  struct s_comma_sep *next;
} t_comma_sep;
*/

t_comma_sep *create_comma_sep_item(t_expr *item, t_comma_sep *next) {
    t_comma_sep *tmp = malloc(sizeof(t_comma_sep));
    tmp->item = item;
    tmp->next = next;
    return tmp;
}

/*
typedef struct s_dec {
  t_type *type;
  t_expr *var_expr;
  char *var_name;
} t_dec;
*/

t_dec *create_dec(t_type *t, char *vname) {
    t_dec *tmp = malloc(sizeof(tmp));
    tmp->type = t;
    tmp->var_name = (vname);
    return tmp;
}

/*
typedef struct s_value {
  e_valtype value_type;
  char *name;
  char *str_lit;
  int int_lit;
  char boolean;
  char char_lit;
} t_value;
*/

t_value *create_value(e_valtype v, char *var_name, char *string_literal,
                      int int_lit, char char_literal, char boolean,
                      t_expr *arr_expr, t_comma_sep *arr_lit) {
    t_value *tmp = malloc(sizeof(t_value));
    // printf("%c", char_literal);
    tmp->value_type = v;
    tmp->name = var_name;
    tmp->str_lit = string_literal;
    tmp->int_lit = int_lit;
    tmp->boolean = boolean;
    tmp->char_lit = char_literal;
    tmp->arr_expr = arr_expr;
    tmp->arr_lit = arr_lit;
    return tmp;
}

// just used for concating lists in multi stmt
t_stmt *last_ele(t_stmt *ele) {
    while (ele->next) ele = ele->next;
    return ele;
}

#pragma endregion

#pragma region printing

void print_indentation(int indent) {
    for (size_t i = 0; i < indent; i++) printf("\t");
}

void print_comment(char *comment, int indent) {
    print_indentation(indent);
    printf("%s", comment);
}

void print_comma_sep(t_comma_sep *cs) {
    if (cs == NULL) return;

    print_expr(cs->item);

    if (cs->next != NULL) {
        printf(", ");
        print_comma_sep(cs->next);
    }
}

void print_type(t_type *type) {
    if (type == NULL) return;
    switch (type->t) {
        case T_INT:
            printf("integer");
            break;
        case T_BOOL:
            printf("boolean");
            break;
        case T_CHAR:
            printf("char");
            break;
        case T_STRING:
            printf("string");
            break;
        case T_AUTO:
            printf("auto");
            break;
        case T_VOID:
            printf("void");
            break;
        case T_ARRAY:
            printf("array [");
            if (type->array_expr != NULL) print_expr(type->array_expr);
            printf("]");
            print_type(type->next);
            break;
    }
}

void print_dec(t_dec *dec) {
    if (dec == NULL) return;
    printf("%s", dec->var_name);
    printf(": ");
    print_type(dec->type);
}

void print_params(t_param_dec *params) {
    if (params == NULL) return;

    print_dec(params->dec);

    if (params->next != NULL) {
        printf(", ");
        print_params(params->next);
    }
}

void print_stmt(t_stmt *stmt, int indent) {
    if (stmt == NULL) return;
    if (stmt->kind == STMT_FOR_ASMT) {
        if (stmt->decl) {
            print_dec(stmt->decl);
            printf(" = ");
            print_expr(stmt->expr);
        } else {
            printf("%s = ", stmt->next_expr->var);
            print_expr(stmt->expr);
        }
        return;
    }
    // printf("printing stmt\n\n");
    print_indentation(indent);
    switch (stmt->kind) {
        case STMT_EXPR:
            print_expr(stmt->expr);
            printf(";");
            break;
        case STMT_ASMT:
            print_dec(stmt->decl);
            printf(" = ");
            print_expr(stmt->expr);
            printf(";");
            break;
        case STMT_DECL:
            print_dec(stmt->decl);
            printf(";");
            break;
        case STMT_COMMENT:
            printf("%s", stmt->comment_text);
            break;
        case STMT_RETURN:
            printf("return ");
            print_expr(stmt->expr);
            printf(";");
            break;
        case STMT_PRINT:
            printf("print ");
            print_comma_sep(stmt->pargs);
            printf(";");
            break;
        case STMT_IF_ELSE:
            printf("if (");
            print_expr(stmt->expr);
            printf(") {\n");
            print_stmt(stmt->body, indent + 1);
            print_indentation(indent);
            printf("}");
            if (stmt->else_body != NULL) {
                printf(" else {\n");
                print_stmt(stmt->else_body, indent + 1);
                print_indentation(indent);
                printf("}\n");
            }
            break;
        case STMT_BLOCK:
            printf("{\n");
            print_stmt(stmt->body, indent + 1);
            print_indentation(indent);
            printf("}");
            break;
        case STMT_WHILE:
            printf("while (");
            print_expr(stmt->expr);
            printf(") {\n");
            print_stmt(stmt->body, indent + 1);
            print_indentation(indent);
            printf("}");
            break;
        case STMT_FOR:
            printf("for(");
            print_stmt(stmt->init_stmt, indent);
            printf(";");
            print_expr(stmt->expr);
            printf(";");
            print_expr(stmt->next_expr);
            printf(") {\n");
            print_stmt(stmt->body, indent + 1);
            print_indentation(indent);
            printf("}");
        case STMT_FOR_ASMT:
            break;
            // default:
            //   // error
            //   perror("unrecognized kind in stmt");
            //   exit(-1);
    }
    printf("\n");
    // printf("end stmt\n\n");
    print_stmt(stmt->next, indent);
}

void print_func(t_func *fn) {
    if (fn == NULL) return;

    printf("%s: function ", fn->name);
    print_type(fn->type);
    printf(" ( ");
    print_params(fn->params);
    if (fn->is_prototype) {
        printf(");");
    } else {
        printf(" ) = {\n");
        print_stmt(fn->statements, 1);
        printf("}");
    }
}

void print_global(t_global *gl) {
    print_dec(gl->dec);

    if (gl->expr != NULL) {
        printf(" = ");
        print_expr(gl->expr);
    }
    printf(";");
}

void print_file(t_file *fl) {
    if (fl == NULL) return;
    if (fl->func != NULL) {
        print_func(fl->func);
    } else if (fl->global != NULL) {
        print_global(fl->global);
    } else if (fl->comment != NULL) {
        print_comment(fl->comment, 0);
    }
    printf("\n");
    print_file(fl->next);
}

/*
typedef enum {
  EXPR_VAL,
  EXPR_OP,
  EXPR_UNARY,
  EXPR_PARENT,
  EXPR_INC,
  EXPR_DEC,
  EXPR_DEREF,
  EXPR_ASMT,
  EXPR_DEREF_ASSN,
  EXPR_FCNT_CALL,
  EXPR_AR_DEREF
} e_expr;
*/

static void print_function_params(t_expr *expr) {
    if (!expr) return;
    printf(", ");
    print_expr(expr->left);
    print_function_params(expr->next);
}

void print_expr(t_expr *expr) {
    if (!expr) return;
    switch (expr->kind) {
        case EXPR_VAL:
            print_value(expr->value);
            break;
        case EXPR_OP:
            print_expr(expr->left);
            printf(" ");
            print_op(expr->op);
            printf(" ");
            print_expr(expr->right);
            break;
        case EXPR_UNARY:
            print_op(expr->op);
            print_expr(expr->left);
            break;
        case EXPR_PARENT:
            printf("(");
            print_expr(expr->left);
            printf(")");
            break;
        // these have to be variables sine we don't nonassignables to be
        // incrimented ex: 5++ is a no no
        case EXPR_INC:
            printf("%s++", expr->var);
            break;
        case EXPR_DEC:
            printf("%s--", expr->var);
            break;
        case EXPR_DEREF:
            printf("[");
            print_expr(expr->left);
            printf("]");
            print_expr(expr->next);
            break;
        case EXPR_ASMT:
            print_value(expr->value);
            printf(" = ");
            print_expr(expr->left);
            break;
        case EXPR_FCNT_CALL:
            printf("%s(", expr->var);
            if (expr->next == NULL) {
                printf(")");
                break;
            }
            print_expr(expr->next->left);
            print_function_params(expr->next->next);
            printf(")");
            break;
        case EXPR_AR_DEREF:
            if (expr->var != NULL) {
                printf("%s", expr->var);
                expr = expr->next;
            }
            printf("[");
            print_expr(expr->left);
            printf("]");
            print_expr(expr->next);
            break;
    }
    return;
}

//  VAL_VAR, VAL_STR_LIT, VAL_INT, VAL_BOOL, VAL_CHAR

void print_value(t_value *val) {
    if (!val) return;
    switch (val->value_type) {
        case VAL_VAR:
            printf("%s", val->name);
            break;
        case VAL_STR_LIT:
            printf("%s", val->str_lit);
            break;
        case VAL_INT:
            printf("%i", val->int_lit);
            break;
        case VAL_CHAR:
            printf("'%c'", val->char_lit);
            break;
        case VAL_BOOL:
            printf("%s", val->boolean ? "True" : "False");
            break;
        case VAL_ARR:
            printf("%s", val->name);
            print_expr(val->arr_expr);
            break;
        case VAL_ARR_LIT:
            printf("{ ");
            print_comma_sep(val->arr_lit);
            printf(" }");
            break;
    }
}

/*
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
*/
void print_op(e_operation op) {
    switch (op) {
        case OP_NOOP:
            printf("invalid operation encountered, exiting");
            exit(-1);
            break;
        case OP_PLUS:
            printf("+");
            break;
        case OP_MINUS:
            printf("-");
            break;
        case OP_MULT:
            printf("*");
            break;
        case OP_DIV:
            printf("/");
            break;
        case OP_MOD:
            printf("%%");
            break;
        case OP_EQUALEQUAL:
            printf("==");
            break;
        case OP_NEQUAL:
            printf("!=");
            break;
        case OP_GT:
            printf(">");
            break;
        case OP_GTEQUAL:
            printf(">=");
            break;
        case OP_LT:
            printf("<");
            break;
        case OP_LTEQUAL:
            printf("<=");
            break;
        case OP_LOGICAL_AND:
            printf("&&");
            break;
        case OP_LOGICAL_OR:
            printf("||");
            break;
        case OP_EXP:
            printf("^");
            break;
        case OP_LOGICAL_NOT:
            printf("!");
            break;
    }
}

#pragma endregion
