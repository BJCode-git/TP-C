generateur.o:  generateur.h generateur.c
	gcc -c generateur.c -Wall -Werror -g
solveur.o:  solveur.h solveur.c
	gcc -c solveur.c -Wall -Werror -g
main: solveur.h generateur.h generateur.o solveur.o main.c
	gcc main.c generateur.o solveur.o -o main -Wall -Werror -g
clean:
	rm -f *.o main