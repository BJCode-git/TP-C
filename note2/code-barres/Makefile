types.o: types.c types.h
	gcc types.c -c -g -Wall

parser.o: parser.c parser.h types.h types.c
	gcc -c parser.c types.c -g -Wall

code-barres:code-barres.c parser.c parser.h types.h types.c
	gcc code-barres.c types.c parser.c -o code-barres -g -Wall

tests: parser.c parser.h types.h types.c
	gcc tests.c types.c parser.c -o tests -g -Wall

clean:
	rm -f *.out *.o tests code-barres