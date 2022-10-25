pair.o: pair.c pair.h tps_unit_test.h
	gcc -c pair.c -g
tests.o: pair.h tps_unit_test.h
	gcc -c tests.c -g
tests: tests.o pair.o
	gcc pair.o tests.o -o tests -g 
clean:
	rm -f *.o tests