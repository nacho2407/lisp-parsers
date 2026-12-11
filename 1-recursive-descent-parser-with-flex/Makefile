all: main

main: lib/include/comp2024.h include/lex.yy.h include/y.tab.h lib/libcomp2024.a src/lex.yy.c src/main.c src/y.tab.c
	gcc -g src/lex.yy.c src/main.c src/y.tab.c -o main -I./include -I./lib/include -L./lib -lcomp2024

lib/libcomp2024.a: lib/src/comp2024.c
	gcc -c lib/src/comp2024.c -o lib/comp2024.o -I./lib/include
	ar rcs lib/libcomp2024.a lib/comp2024.o
	rm -f lib/comp2024.o

src/lex.yy.c: src/lex.l
	flex -o src/lex.yy.c src/lex.l

zip: lib/include lib/libcomp2024.a src/lex.l include/lex.yy.h src/main.c Makefile README.md src/y.tab.c include/y.tab.h
	zip -r main.zip lib/include lib/libcomp2024.a src/lex.l include/lex.yy.h src/main.c Makefile README.md src/y.tab.c include/y.tab.h

clean: 
	rm -f main lib/libcomp2024.a src/lex.yy.c main.zip
