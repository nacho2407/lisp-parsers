all: main

main: lib/include/comp2024.h lex.yy.h y.tab.h lib/libcomp2024.a lex.yy.c main.c y.tab.c
	gcc -g lex.yy.c main.c y.tab.c -o main -I./lib/include -L./lib -lcomp2024

lib/libcomp2024.a: lib/src/comp2024.c
	gcc -c lib/src/comp2024.c -o lib/comp2024.o -I./lib/include
	ar rcs lib/libcomp2024.a lib/comp2024.o
	rm -f lib/comp2024.o

lex.yy.c: lex.l
	flex lex.l

zip: lib/include lib/libcomp2024.a lex.l lex.yy.h main.c Makefile README.md y.tab.c y.tab.h
	zip -r main.zip lib/include lib/libcomp2024.a lex.l lex.yy.h main.c Makefile README.md y.tab.c y.tab.h

clean: 
	rm -f main lib/libcomp2024.a lex.yy.c main.zip
