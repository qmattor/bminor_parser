# Copyright 2024 © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED

all: parser.tab.c lex.yy.c struct_stuff.c
	make -C libft
	gcc -o parser.out main.c $^ libft/libft.a

lex.yy.c: scanner.ll
	flex $^

#please never speak of this
parser.tab.c: parser.y
	bison -d $^
	touch tmp
	echo "#include \"struct_func_decs.h\"\n#include \"structs.h\"" > tmp
	cat parser.tab.h >> tmp
	cat tmp > parser.tab.h
	rm tmp

clean:
	make -C libft fclean
	rm -f lex.yy.c lex.yy.o parser.tab.c parser.tab.h parser.out tester.out


test: all
	make -C libft
	gcc tester.c libft/libft.a -o tester.out

re: clean all
