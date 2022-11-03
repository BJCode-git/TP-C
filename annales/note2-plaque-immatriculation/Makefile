generer-plaque: generer-plaque-main.o generer-plaque.o
	gcc -o generer-plaque generer-plaque.o generer-plaque-main.o

generer-plaque.o: generer-plaque.c
	gcc -o generer-plaque.o -c generer-plaque.c
	
generer-plaque-main.o: generer-plaque-main.c
	gcc -o generer-plaque-main.o -c generer-plaque-main.c

custom-plaque: custom-plaque.c generer-plaque.h generer-plaque.c
	gcc custom-plaque.c generer-plaque.c -o custom-plaque 
clean:
	rm -f *.o custom-plaque