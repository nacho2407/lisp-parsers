all: main

main: include/ast.h ast.c lex.yy.c main.c y.tab.c y.tab.h
	gcc -g ast.c lex.yy.c main.c y.tab.c -o main -I./include

lex.yy.c: lex.l
	flex lex.l

y.tab.c: yacc.y
	bison -dy yacc.y

y.tab.h: yacc.y
	bison -dy yacc.y

clean:
	rm -f main lex.yy.c y.tab.c y.tab.h
