## Tri

Ecrire **dans un fichier d'entête `sort.h`** 3 fonctions dont les signatures sont les suivantes :

```c
void swap(int *array, int i, int j);
int cmp(const int *array, int i, int j);
void sort(int *array, int length);
```

La fonction `swap` doit echanger les valeurs du tableau `array` aux indices `i` et `j`.
La fonction `cmp` doit comparer les valeurs du tableau `array` aux indices `i` et `j` et retourne :
* 0 si la valeur en `i` est égal à la valeur en `j`.
* < 0 si la valeur en `i` est inférieure à la valeur en `j`.
* > 0 si la valeur en `i` est supérieur à la valeur en `j`.

La fonction `sort` doit trier le tableau `array` **en utilisant uniquement les 2 fonctions ci-dessus.**

Utiliser le fichier `sort.c` pour tester vos fonctions.