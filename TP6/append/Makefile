tests : tests.o append.o
	gcc -o tests tests.o append.o

append.o : append.c tps_unit_test.h append.h
	gcc -c -Wall append.c
tests.o : tests.c tps_unit_test.h append.h
	gcc -c -Wall tests.c

