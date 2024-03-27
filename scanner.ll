%option yylineno
%{
	// Copyright © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED
	// 2024

	#include "parser.tab.h"
	#include <stdlib.h>
	#include "libft/libft.h"
	char *comment();
%}

%%
"/*"						{yylval.str_lit = comment();return(COMMENT);}
":"							return(COLON);
"integer"					return(INTEG);
"boolean"					return(BOOL);
"char"						return(CHAR);
"string"					return(STRING);
"array"						return(ARRAY);
"auto"						return(AUTO);
"void"						return(VOID);
"if"						return(IF);
"else"						return(ELSE);
"true"						return(TRUE);
"false"						return(FALSE);
"for"						return(FOR);
"while"						return(WHILE);
"function"					return(FUNC);
"print"						return(PRINT);
"return"					return(RETN);
[a-zA-Z_][a-zA-Z_0-9]*		{yylval.str_lit = ft_strdup(yytext); return(VAR);}
[+-]?[0-9]+					{yylval.int_lit = atoi(yytext); return(NUMBER);}
"//".*						{yylval.str_lit = ft_strdup(yytext); return(COMMENT);}
"!="						return(NEQUAL);
"=="						return(EQUALEQUAL);
"<="						return(LTEQUAL);
">="						return(GTEQUAL);
"="							return(EQUAL);
"<"							return(LT);
">"							return(GT);
";"							return(SEMI);
"--"						return(DEC);
"++"						return(INC);
"-"							return(MINUS);
"+"							return(PLUS);
"*"							return(MULT);
"/"							return(DIV);
"("							return(OPEN_PARENT);
")"							return(CLOSE_PARENT);
"{"							return(OPEN_BRACKET);
"}"							return(CLOSE_BRACKET);
"["							return(OPEN_SQUARE_BRACKET);
"]"							return(CLOSE_SQUARE_BRACKET);
"&&"						return(LOGICAL_AND);
"||"						return(LOGICAL_OR);
"!"							return(LOGICAL_NOT);
"^"							return(EXP);
"%"							return(MOD);
["]([^\\^"]|\\.){0,255}["]	{yylval.str_lit = ft_strdup(yytext); return(STRING_LITERAL);}
[']([^\\]|\\.)[']			{yylval.char_lit = yytext[1]; return(CHAR_LITERAL);}
","							return(COMMA);
[ \t\n]						;
.							return(JUNK);
%%
int yywrap(void) {return 1;}

typedef struct s_ll {
	char c;
	struct s_ll *next;} t_ll;

int size(t_ll *head) {
	if (head) return size(head->next) + 1;
	return 0;
}

char *comment () {
	char c = 'a';
	t_ll *head = malloc(sizeof(t_ll));
	t_ll *tmp = head;
	tmp->c = '/';
	tmp = tmp->next = malloc(sizeof(t_ll));
	tmp->c = '*';
	tmp = tmp->next = malloc(sizeof(t_ll));
	while (c != '/' && c) {
		while (c != '*' && c){
			tmp->c = c = input();
			tmp->next = malloc(sizeof(t_ll));
			tmp = tmp->next;
		}
		tmp->c = c = input();
		tmp->next = malloc(sizeof(t_ll));
		tmp = tmp->next;
		tmp->next = NULL;
	}
	char *str = ft_strnew(size(head));
	for(int x = 0; head != NULL; x++)
	{
		tmp = head;
		str[x] = head->c;
		head = head->next;
		free(tmp);
	}
	return str;
}
