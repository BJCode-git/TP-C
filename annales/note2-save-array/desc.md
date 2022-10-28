## Sauvegarde de tableau

Ecrire une fonction `save_array` qui prend en argument pointeur vers 
un tableau de `double`, sa taille, et un chemin vers un fichier. `save_array` doit 
sauvegarder le tableau dans le fichier (au format texte), en écrivant chaque élément sur une ligne.
Les nombres doivent être écrit en format scientifique (format `%e`).
La fonction doit être déclarée dans `array_io.h` et implémentée dans `array_io.c`.

Le fichier `tests.c` contient un programme `C` permettant de tester votre fonction.

Vos devez écrire un Makefile pour compiler `tests.c`. Le Makefile doit aussi
contenir une règle `clean` qui permet de supprimer les fichiers temporaires
et les fichiers executables.
