checked-int.o: checked-int.c checked-int.h
	gcc -c checked-int.c -g
tests.o: tps_unit_test.h checked-int.h tests.c
	gcc -c tests.c -g
tests: checked-int.o tests.o
	gcc checked-int.o tests.o -o tests -g
clean:
	rm -f *.o tests