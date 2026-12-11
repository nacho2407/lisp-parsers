all: main

main: include/ast.h src/ast.c src/lex.yy.c src/main.c src/y.tab.c include/y.tab.h
	gcc -g src/ast.c src/lex.yy.c src/main.c src/y.tab.c -o main -I./include

src/lex.yy.c: src/lex.l
	flex -o src/lex.yy.c src/lex.l

src/y.tab.c: src/yacc.y
	bison -y --defines=include/y.tab.h -o src/y.tab.c src/yacc.y

include/y.tab.h: src/yacc.y
	bison -y --defines=include/y.tab.h -o src/y.tab.c src/yacc.y

zip: include/ast.h src/ast.c src/lex.l src/main.c Makefile README.md src/yacc.y
	zip main.zip include/ast.h src/ast.c src/lex.l src/main.c Makefile README.md src/yacc.y

clean:
	rm -f main src/lex.yy.c src/y.tab.c include/y.tab.h main.zip
