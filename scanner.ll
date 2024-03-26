%option yylineno
%{
	// Copyright © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED
	// 2024

	#include "parser.tab.h"
	#include <stdlib.h>
	#include "libft/libft.h"
	// #include "libft/libft.a"
	void comment();
%}

%%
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
"/*".*"*/"					{yylval.str_lit = ft_strdup(yytext);return(COMMENT);}
"//".*\n					return(COMMENT);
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
[']([^\\]|\\.)[']			{yylval.char_lit = yytext[0]; return(CHAR_LITERAL);}
","							return(COMMA);
[ \t\n]						;
.							return(JUNK);
%%
int yywrap(void) {return 1;}
/* void comment (){
	printf("in comment\n");
	char c = 'a';
	// char *str = ft_strnew(0);
	// char *tmp = str;
	while (c != '/' && c != 0) {
		while (c != '*' && c != 0){
			c = input();
		}
		c = input();
	}
	// yytext = str; 
} */
