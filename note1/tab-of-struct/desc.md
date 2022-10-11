## Tab of Struct

Dans un fichier `tab-of-struct.h`, définissez la struture `student_t` contenant un pointeur vers une chaîne de caractères `name` et un entier `birth_year` de type `short` et un entier `id` de type `long long`.

Vous devez écrire une fonction `initTabOfStruct` qui prend en paramètre un entier `s` de type `size_t` et trois tableaux `names`, `birth_years` et `ids` (de taille `s`) et qui retourne un tableau de `student_t` de taille `s`. Le i-ème élément du tableau retourné doit avoir comme nom une copie du i-ème élément du tableau `names`, comme année de naissance le i-ème élément du tableau `birth_year` et comme identifiant le i-ème élément du tableau `ids`.

En cas de problème, la fonction retourne `NULL`.

Vous devez aussi écrire une fonction `freeTabOfStruct` qui prend en paramètre une taille et un tableau de `student_t` de la taille donnée et qui libère la mémoire allouée pour ce tableau.

Regardez le programme test `tests.c` en cas de doute.

