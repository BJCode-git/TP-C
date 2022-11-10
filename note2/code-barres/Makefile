types.o: types.c types.h
	gcc types.c -c -g -Wall


parser.o: parser.c parser.h types.o
	gcc -c parser.c parser.o

code-barres:code-barres.c types.o parser.o
	gcc code-barres.c types.o parser.o -o code-barres -g -Wall

tests: types.o parser.o
	gcc tests.c types.o parser.o -o tests -g -Wall

clean:
	rm -f *.out *.o tests code-barres