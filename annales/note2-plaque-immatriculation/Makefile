generer-plaque: generer-plaque-main.o generer-plaque.o
	gcc -o generer-plaque generer-plaque.o generer-plaque-main.o -g

generer-plaque.o: generer-plaque.c
	gcc -o generer-plaque.o -c generer-plaque.c -g
	
generer-plaque-main.o: generer-plaque-main.c
	gcc -o generer-plaque-main.o -c generer-plaque-main.c -g

custom-plaque: custom-plaque.c generer-plaque.o
	gcc custom-plaque.c generer-plaque.o -o custom-plaque -g
clean:
	rm -f *.o custom-plaque