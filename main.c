// Copyright 2024 © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED

#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>

extern char *yytext;
extern int yylex();
extern int yyparse();
extern int yyerror(char *str);
extern t_file *tree;

int main(void) {
  if (yyparse()) {
    printf("parse failure\n");
    return 1;
  } else {
    print_file(tree);
  }
  return 0;
}
