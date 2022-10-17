
#tps_unit_test.o: tps_unit_test.h
#	gcc -Wall tps_unit_test.o

linked-list.o: linked-list.c tps_unit_test.h linked-list.h
	gcc -c -Wall linked-list.c -o linked-list.o

tests.o: tests.c tps_unit_test.h linked-list.h
	gcc -c -Wall tests.c -o tests.o

tests: tests.o linked-list.o
	gcc -o tests tests.o linked-list.o

clean:
	rm -f tests *.o 
