// Copyright © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED
// 2024


%{


	#include<stdio.h>
	#include<stdlib.h>
	#include<stdarg.h>
	#include "structs.h"
	#include "struct_func_decs.h"
	#include "libft/libft.h"


	extern char *yytext;
	extern int yylex();
	extern int yyerror( char *str );
	void print(int tabnum, char *fmt, ...);
	t_file *tree;
%}


%union{
	int int_lit;
	char char_lit;
	char *str_lit;
	e_operation op;
	t_type *type;
	t_file *file;
	t_global *global;
	t_func *func;
	t_stmt *stmt;
	t_expr *expr;
	t_param_dec *pdec;
	t_value *value;
	t_dec *dec;
	t_comma_sep *csep;
	t_array_literal *alit;
}


%token INTEG
%token BOOL
%token CHAR
%token STRING
%token ARRAY
%token AUTO
%token VOID
%token IF
%token ELSE
%token TRUE
%token FALSE
%token FOR
%token WHILE
%token FUNC
%token PRINT
%token RETN
%token <str_lit> VAR
%token COLON
%token <str_lit> COMMENT
%token <int_lit> NUMBER
%token <char_lit> CHAR_LITERAL
%token EQUAL
%token NEQUAL
%token EQUALEQUAL
%token LTEQUAL
%token GTEQUAL
%token LT
%token GT
%token SEMI
%token MINUS
%token PLUS
%token MULT
%token DIV
%token OPEN_PARENT
%token CLOSE_PARENT
%token OPEN_BRACKET
%token CLOSE_BRACKET
%token OPEN_SQUARE_BRACKET
%token CLOSE_SQUARE_BRACKET
%token <str_lit> STRING_LITERAL
%token COMMA
%token LOGICAL_AND
%token LOGICAL_OR
%token LOGICAL_NOT
%token EXP
%token MOD
%token INC
%token DEC
%token JUNK



/* NOT TYPED
param_dec
*/

%type <file>	file
%type <global>	globals
%type <func>	func
%type <stmt>	stmt multi_stmt b_stmt forasmt
%type <expr>	expr forend param_input arr_deref
%type <type>	func_type ptype type
%type <pdec>	param_dec
%type <value>	value assnable nonassnble
%type <dec>		decla p_dec
%type <csep>	comma_sep comma_sep_ar
%type <alit>	arr_literal
%type <op>		op





%start start


/* %define parse.error custom */
%%

//level 0

start		: file { tree = $1}

file		: func													{$$ = create_file($1, NULL, NULL, NULL)}
			| func file												{$$ = create_file($1, NULL, NULL, $2)}
			| COMMENT												{$$ = create_file(NULL, NULL, $1, NULL);}
			| COMMENT file											{$$ = create_file(NULL, NULL, $1, $2);}
			| globals												{$$ = create_file(NULL, $1, NULL, NULL)}
			| globals file											{$$ = create_file(NULL, $1, NULL, $2)}
			;


//level 1
globals		: decla EQUAL arr_literal SEMI							{$$ = create_global($1,  NULL, $3)}
			| decla EQUAL expr SEMI									{$$ = create_global($1, $3, NULL)}
			| decla SEMI											{$$ = create_global($1, NULL, NULL)}
			;

//t_type *t, char *name, t_param_dec *p, t_stmt *stmts, char is_ptype
func		: VAR COLON FUNC func_type OPEN_PARENT param_dec CLOSE_PARENT EQUAL OPEN_BRACKET multi_stmt CLOSE_BRACKET
			{$$ = create_func($4, $1, $6, $10, 0)}
			| VAR COLON FUNC func_type OPEN_PARENT CLOSE_PARENT SEMI
			{$$ = create_func($4, $1, NULL, NULL, 0)}
			| VAR COLON FUNC func_type OPEN_PARENT CLOSE_PARENT EQUAL OPEN_BRACKET multi_stmt CLOSE_BRACKET
			{$$ = create_func($4, $1, NULL, $9, 0)}
			| VAR COLON FUNC func_type OPEN_PARENT param_dec CLOSE_PARENT EQUAL OPEN_BRACKET CLOSE_BRACKET
			{$$ = create_func($4, $1, $6, NULL, 0)}
			| VAR COLON FUNC func_type OPEN_PARENT param_dec CLOSE_PARENT SEMI
			{$$ = create_func($4, $1, $6, NULL, 1)}
			| VAR COLON FUNC func_type OPEN_PARENT CLOSE_PARENT SEMI
			{$$ = create_func($4, $1, NULL, NULL, 1)}
			| VAR COLON FUNC func_type OPEN_PARENT CLOSE_PARENT EQUAL OPEN_BRACKET CLOSE_BRACKET
			{$$ = create_func($4, $1, NULL, NULL, 0)}
			;


//level 2
/* e_stmt k, t_dec *d, t_expr *ie, t_expr *e, t_comma_sep *p,t_expr *ne, t_stmt *b, t_stmt *eb, t_stmt *n */
multi_stmt	: stmt
			{$$ = $1}
			| COMMENT
			{$$ = create_stmt(STMT_COMMENT, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, $1)}
			| COMMENT multi_stmt
			{$$ = create_stmt(STMT_COMMENT, NULL, NULL, NULL, NULL, NULL, NULL, NULL, $2, $1)}
			| multi_stmt multi_stmt
			{last_ele($1)->next = $2; $$ = $1 }
			| OPEN_BRACKET multi_stmt CLOSE_BRACKET
			{$$ = $2}
			;

b_stmt		: OPEN_BRACKET multi_stmt CLOSE_BRACKET
			{$$ = $2}
			| stmt
			{$$ = $1}
			| OPEN_BRACKET CLOSE_BRACKET
			{$$ = NULL}
			;


//(e_stmt k, t_dec *d, t_stmt *ie, t_expr *e, t_comma_sep *p, t_expr *ne, t_stmt *b, t_stmt *eb, t_stmt *n, char *c)
stmt		: expr SEMI {$$ = create_stmt(STMT_EXPR, NULL, NULL, $1, NULL, NULL, NULL, NULL, NULL, NULL);}
			| decla SEMI {$$ = create_stmt(STMT_DECL, $1, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL)}
			| decla EQUAL expr SEMI {$$ = create_stmt(STMT_ASMT, $1, NULL, $3, NULL, NULL, NULL, NULL, NULL, NULL)}
			| PRINT SEMI {$$ = create_stmt(STMT_PRINT, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL)}
			| PRINT comma_sep SEMI {$$ = create_stmt(STMT_PRINT, NULL, NULL, NULL, $2, NULL, NULL, NULL, NULL, NULL)}
			| RETN expr SEMI {$$ = create_stmt(STMT_RETURN, NULL, NULL, $2, NULL, NULL, NULL, NULL, NULL, NULL)}
			| IF OPEN_PARENT expr CLOSE_PARENT b_stmt {$$ = create_stmt(STMT_IF_ELSE, NULL, NULL, $3, NULL, NULL, $5, NULL, NULL, NULL)}
			| IF OPEN_PARENT expr CLOSE_PARENT b_stmt ELSE b_stmt {$$ = create_stmt(STMT_IF_ELSE, NULL, NULL, $3, NULL, NULL, $5, $7, NULL, NULL)}
			| WHILE OPEN_PARENT expr CLOSE_PARENT b_stmt {$$ = create_stmt(STMT_WHILE, NULL, NULL, $3, NULL, NULL, $5, NULL, NULL, NULL)}
			| FOR OPEN_PARENT forasmt expr SEMI forend CLOSE_PARENT b_stmt {$$ = create_stmt(STMT_FOR, NULL, $3, $4, NULL, $6, $8, NULL, NULL, NULL)}
			| FOR OPEN_PARENT forasmt SEMI forend CLOSE_PARENT b_stmt {$$ = create_stmt(STMT_FOR, NULL, $3, NULL, NULL, $5, $7, NULL, NULL, NULL)}
			;


//level 3

//(e_expr kind, t_expr *left_expr, t_expr *right_expr, char *var_name, t_expr *next_expr, e_operation o)

//  EXPR_VAR,
//  EXPR_OP,
//  EXPR_UNARY,
//  EXPR_PARENT,
//  EXPR_INC,
//  EXPR_DEC,
//  EXPR_DEREF,
//  EXPR_ASMT,
//  EXPR_DEREF_ASSN,
//  EXPR_NEGATE,
//  EXPR_BOOL_NOT

//e_expr kind, t_expr *left_expr, t_expr *right_expr, char *var_name, t_expr *next_expr, e_operation o, t_value *v
expr		: value	{$$ = create_expr(EXPR_VAL, NULL, NULL, NULL, NULL, OP_PLUS, $1)}
			| expr op expr	{$$ = create_expr(EXPR_OP, $1, $3, NULL, NULL, $2, NULL)}
			| LOGICAL_NOT expr	{$$ = create_expr(EXPR_UNARY, $2, NULL, NULL, NULL, OP_LOGICAL_NOT, NULL)}
			| MINUS expr	{$$ = create_expr(EXPR_UNARY, $2, NULL, NULL, NULL, OP_MINUS, NULL)}
			| OPEN_PARENT expr CLOSE_PARENT	{$$ = create_expr(EXPR_PARENT, $2, NULL, NULL, NULL, OP_NOOP, NULL)}
			| VAR OPEN_PARENT param_input CLOSE_PARENT	{$$ = create_expr(EXPR_FCNT_CALL, NULL, NULL, $1, $3, OP_NOOP, NULL)}
			| VAR OPEN_PARENT CLOSE_PARENT	{$$ = create_expr(EXPR_FCNT_CALL, NULL, NULL, $1, NULL, OP_NOOP, NULL)}
			| VAR INC	{$$ = create_expr(EXPR_INC, NULL, NULL, $1, NULL, OP_NOOP, NULL)}
			| VAR DEC	{$$ = create_expr(EXPR_DEC, NULL, NULL, $1, NULL, OP_NOOP, NULL)}
			| assnable EQUAL expr	{$$ = create_expr(EXPR_ASMT, $3, NULL, NULL, NULL, OP_NOOP, $1)}
			;

// level 4
//(e_valtype v, char *var_name, char *string_literal, int value, char char_literal, char boolean)

value		: assnable		{$$ = $1}
			| nonassnble	{$$ = $1}
			;

assnable	: VAR				{$$ = create_value(VAL_VAR, $1, NULL, 0, -1, -1, NULL);}
			| VAR arr_deref		{$$ = create_value(VAL_ARR, $1, NULL, 0, -1, -1, $2);}
			;

nonassnble	: NUMBER			{$$ = create_value(VAL_INT, NULL, NULL, $1, -1, -1, NULL);}
			| CHAR_LITERAL		{$$ = create_value(VAL_CHAR, NULL, NULL, 0, $1, -1, NULL);}
			| TRUE				{$$ = create_value(VAL_BOOL, NULL, NULL, 0, -1, 1, NULL);}
			| FALSE				{$$ = create_value(VAL_BOOL, NULL, NULL, 0, -1, 0, NULL);}
			| STRING_LITERAL	{$$ = create_value(VAL_STR_LIT, NULL, $1, 0, -1, -1, NULL);}

op			: PLUS			{$$ = OP_PLUS}
			| MINUS			{$$ = OP_MINUS}
			| MULT			{$$ = OP_MULT}
			| DIV			{$$ = OP_DIV}
			| MOD			{$$ = OP_MOD}
			| EQUALEQUAL	{$$ = OP_EQUALEQUAL}
			| NEQUAL		{$$ = OP_NEQUAL}
			| GT			{$$ = OP_GT}
			| GTEQUAL		{$$ = OP_GTEQUAL}
			| LT			{$$ = OP_LT}
			| LTEQUAL		{$$ = OP_LTEQUAL}
			| LOGICAL_AND	{$$ = OP_LOGICAL_AND}
			| LOGICAL_OR	{$$ = OP_LOGICAL_OR}
			| EXP			{$$ = OP_EXP}
			;


//type stuff

//(e_type t, int nu, t_type *ne)
type		: INTEG		{$$ = create_type(T_INT, NULL, NULL)}
			| BOOL		{$$ = create_type(T_BOOL, NULL , NULL)}
			| CHAR		{$$ = create_type(T_CHAR, NULL, NULL)}
			| STRING	{$$ = create_type(T_STRING, NULL, NULL)}
			| AUTO		{$$ = create_type(T_AUTO, NULL, NULL)}
			| ARRAY OPEN_SQUARE_BRACKET expr CLOSE_SQUARE_BRACKET type {$$ = create_type(T_ARRAY, $3, $5)}
			| ARRAY OPEN_SQUARE_BRACKET CLOSE_SQUARE_BRACKET type {$$ = create_type(T_ARRAY, NULL, $4)}
			;

ptype		: INTEG		{$$ = create_type(T_INT, NULL, NULL)}
			| BOOL		{$$ = create_type(T_BOOL, NULL , NULL)}
			| CHAR		{$$ = create_type(T_CHAR, NULL, NULL)}
			| STRING	{$$ = create_type(T_STRING, NULL, NULL)}
			| AUTO		{$$ = create_type(T_AUTO, NULL, NULL)}
			| ARRAY OPEN_SQUARE_BRACKET CLOSE_SQUARE_BRACKET ptype {$$ = create_type(T_ARRAY, NULL, $4)}
			;

p_dec		: VAR COLON ptype {$$ = create_dec($3, $1)};

param_dec	: p_dec					{$$ = create_param_dec($1, NULL)}
			| p_dec COMMA param_dec	{$$ = create_param_dec($1, $3)}
			;

func_type	: type			{$$ = $1}
			| VOID			{$$ = create_type(T_VOID, 0, NULL)}
			;
//
arr_deref	: OPEN_SQUARE_BRACKET expr CLOSE_SQUARE_BRACKET				{$$ = create_expr(EXPR_DEREF, $2, NULL, NULL, NULL, OP_NOOP, NULL)}
			| OPEN_SQUARE_BRACKET expr CLOSE_SQUARE_BRACKET arr_deref	{$$ = create_expr(EXPR_DEREF, $2, NULL, NULL, $4, OP_NOOP, NULL)}


param_input	: expr						{$$ = create_expr(EXPR_FCNT_CALL, $1, NULL, NULL, NULL, OP_NOOP, NULL)}
			| expr COMMA param_input	{$$ = create_expr(EXPR_FCNT_CALL, $1, NULL, NULL, $3, OP_NOOP, NULL)}
			;

comma_sep	: expr					{$$ = create_comma_sep_item($1, NULL)}
			| expr COMMA comma_sep	{$$ = create_comma_sep_item($1, $3)}

// NOT IMPLIMENTED
comma_sep_ar: arr_literal						{$$ = NULL}
			| arr_literal COMMA comma_sep_ar	{$$ = NULL}

arr_literal	: OPEN_BRACKET CLOSE_BRACKET				{$$ = NULL}
			| OPEN_BRACKET comma_sep CLOSE_BRACKET		{$$ = NULL}
			| OPEN_BRACKET comma_sep_ar CLOSE_BRACKET	{$$ = NULL}
			;
// PLS FIXY

decla		: VAR COLON type	{$$ = create_dec($3, $1)}
			;

//misc
//e_stmt k, t_dec *d, t_stmt *ie, t_expr *e, t_comma_sep *p,t_expr *ne, t_stmt *b, t_stmt *eb, t_stmt *n
// for stmt doesn't hold a var, which is a problem
//e_expr kind, t_expr *left_expr, t_expr *right_expr,char *var_name, t_expr *next_expr, e_operation o,t_value *v
forasmt		: SEMI								{$$ = NULL}
			| VAR EQUAL expr SEMI				{$$ = create_stmt(STMT_FOR_ASMT, NULL, NULL, $3, NULL, create_expr(EXPR_VAL, NULL, NULL, $1, NULL, OP_NOOP, NULL), NULL, NULL, NULL, NULL)}
			| decla EQUAL expr SEMI				{$$ = create_stmt(STMT_FOR_ASMT, $1, NULL, $3, NULL, NULL, NULL, NULL, NULL, NULL)}
			;
//e_expr kind, t_expr *left_expr, t_expr *right_expr, char *var_name, t_expr *next_expr, e_operation o, t_value *v
forend		:	{$$ = NULL}
			| VAR EQUAL expr	{$$ = create_expr(EXPR_ASMT, $3, NULL, $1, NULL, OP_NOOP, NULL)}
			| VAR INC			{$$ = create_expr(EXPR_INC, NULL, NULL, $1, NULL, OP_NOOP, NULL)}
			| VAR DEC			{$$ = create_expr(EXPR_DEC, NULL, NULL, $1, NULL, OP_NOOP, NULL)}
			;

%%

//So the gist is that I believe this is essentially just a linter


int yyerror( char *str ) {
	printf("parse error: %s\n",str);
	return 0;
}

void print(int tabnum, char *fmt, ...){
	va_list args;
	va_start(args, fmt);
	for (size_t x = 0; x < tabnum; x++)
		printf("\t");
	printf(fmt, args);
	printf("\n");
	va_end(args);
}

