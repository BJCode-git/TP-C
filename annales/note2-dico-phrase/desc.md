# Recherche dans un dictionnaire

* Remarque 1: cet exercice ne comptera que très peut dans la note finale du TP, peut-être 1/10
* Remarque 2: la compilation seule ne donne aucun point


Vous devez créer un programme `search` qui prend en argument de ligne de commande une phrase et qui souligne les mots qui n'existent pas dans le dictionnaire (le même que précédemment).

Votre programme doit afficher le texte initial sur sur la ligne suivante le caractère `^` à l'emplacement des mots qui ne sont pas dans le dictionnaire.

Le problème étant très complexe, certaines simplifications pourront être réalisées (comme ajouter certains mots dans votre programme dans le dictionnaire, ou le fait de considérer qu'un apostrophe peut être remplacé par un 'e') pour que les tests passent mais il ne faut pas écrire en dure les réponses!!!

### Exemple 1

```bash
$ ./search "pourquoi??? parcke!"
pourquoi??? parcke!
            ^^^^^^
```

### Exemple 2
```bash
$ ./search "qu'y a-t-il dans l'antre du dragonn???? je ne saiis pas!"
qu'y a-t-il dans l'antre du dragonn???? je ne saiis pas!
                            ^^^^^^^           ^^^^^     
```
