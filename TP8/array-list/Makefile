array-list.o: array-list.c array-list.h
	gcc -c array-list.c -g
tests.o: array-list.h tps_unit_test.h
	gcc -c tests.c -g
tests: tests.o array-list.o
	gcc array-list.o tests.o -o tests -g 
clean:
	rm -f *.o tests