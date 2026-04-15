LEX=flex
YACC=bison
CC=gcc

all: toyc

toycrun: src/toyc
	./src/toyc tests/test_for.toyc

toyc: src/lexer.c src/parser.tab.c src/semantic.o src/ast.o src/tac.o src/optimizer.o src/codegen.o src/main.o
	$(CC) -o src/toyc src/parser.tab.c src/lexer.c src/semantic.o src/ast.o src/tac.o src/optimizer.o src/codegen.o src/main.o

src/lexer.c: src/lexer.l
	$(LEX) -o src/lexer.c src/lexer.l

src/parser.tab.c: src/parser.y
	$(YACC) -d -o src/parser.tab.c src/parser.y

src/semantic.o: src/semantic.c src/semantic.h src/ast.h
	$(CC) -c -o src/semantic.o src/semantic.c

src/ast.o: src/ast.c src/ast.h
	$(CC) -c -o src/ast.o src/ast.c

src/tac.o: src/tac.c src/tac.h
	$(CC) -c -o src/tac.o src/tac.c

src/optimizer.o: src/optimizer.c src/optimizer.h
	$(CC) -c -o src/optimizer.o src/optimizer.c

src/codegen.o: src/codegen.c src/codegen.h src/tac.h
	$(CC) -c -o src/codegen.o src/codegen.c

src/main.o: src/main.c src/semantic.h src/tac.h src/optimizer.h src/codegen.h
	$(CC) -c -o src/main.o src/main.c

clean:
	rm -f src/lexer.c src/parser.tab.c src/parser.tab.h src/toyc src/semantic.o src/ast.o src/tac.o src/optimizer.o src/codegen.o src/main.o
