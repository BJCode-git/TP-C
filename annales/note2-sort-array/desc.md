## Sauvegarde de tableau

Ecrire programme `sort-array` qui prend deux arguments de ligne de commande.
Le premier est le chemin vers un fichier contenant une liste de `double`
(un nombre par ligne). Le deuxième est un chemin vers un fichier (qui existe ou non).
Votre programme doit récupérer tous les nombre présent dans le premier fichier, 
les trier et sauvegarder ces nombres dans l'ordre croissant dans le deuxième fichier
(en écrasant le fichier s'il existe déjà) en utilisant le même format que
l'exercice précédent.

**On pourra supposer qu'il n'y a jamais plus de 10000 nombres.**

En cas de problème votre programme devra renvoyer un code d'erreur en respectant
la convention suivante:
* code d'erreur 1 : le programme n'est pas appelé avec le bon nombre d'arguments
* code d'erreur 2 : le premier fichier ne peut pas être ouvert
* code d'erreur 3 : le deuxième fichier ne peut pas être ouvert
* code d'erreur 4 : autres erreurs (notament erreur de format dans le premier fichier)

Lors de l'execution de test.sh, la compilation sera réalisée avec
`make clean` suivi de `make sort-array`. Assurez-vous que votre programme
compile correctement avec ces commandes.


### Exemples

```code
$ ./sort-array
Il faut deux fichiers en arguments
$ echo $?
1
```


```code
$ cat fichier1.txt
0.5
-5.00
$ ./sort-array fichier1.txt fichier2.txt
$ cat fichier2.txt
-5.00
0.5
```
