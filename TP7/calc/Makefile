LIBS += -lm

calc-io.o: calc-io.h calc-io.c
	gcc -c calc-io.c $(LIBS) -Wall
#-lm
parser.o: parser.h parser.c 
	gcc -c parser.c -Wall

calc.o: calc.c calc-io.h parser.h
	gcc -c calc.c -Wall $(LIBS)

calc: calc.o parser.o calc-io.o
	gcc -o calc calc.o parser.o calc-io.o -Wall $(LIBS)

tests: tests.c calc-io.o parser.o
	gcc tests.c parser.o calc-io.o -Wall $(LIBS) -o tests -g 
	
clean:
	rm -f tests calc *.o *.log log.txt