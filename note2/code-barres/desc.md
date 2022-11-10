## Code-Barres

Faire un programme qui décode un code-barres.

Un code-barres est une successions de ligne noires de différentes épaisseurs. On la représente par une chaine de caractères composée des caractères `'#'` et `' '` (espace) uniquement.
Un code-barres se décode pour donner une chaine de caractères pouvant contenir des lettres et quelques caractères spéciaux.
La manière dont un code-barres se décode dépend du **code**. Dans ce TP, on utilisera 2 codes différents. Dans la première partie on utilisera uniquement le code V1. Par exemple, dans un code-barres, la suite `"# ##  "` se décode en `'C'`


* Vous devez écrire une fonction `parser_return_type_t parse(const char * str, char ** out);`, déclarée dans un fichier `parser.h` et implémentée dans un fichier `parser.c`. Cette fonction prend en entrée une chaine de caractères `str` contenant un code-barres (voir les exemples plus bas et dans `tests.c`) et un pointeur vers une chaine de caractères afin d'y retourner, sous forme de pointeur, la chaine de caractères décodée. Elle retourne une valeur `enum` de type `parser_return_type_t`, définie dans `types.h`. Cette fonction est testé par le programme de test `tests.c`.
* Vous devez écrire un programme `code-barres` (implémenté dans un fichier source `code-barres.c` avec un main) qui prend 2 arguments de ligne de commandes qui sont des chemins vers deux fichiers, un fichier d'entrée et un fichier de sortie, respectivement. Votre programme doit lire la première ligne du fichier d'entrée qui contient un code-barres, et doit écrire le résultat décodé dans le fichier de sortie. 
**On pourra supposer qu'un code est toujours sur une ligne de moins de 2000 caractères.** Si le fichier de sortie n'est pas fourni, votre programme doit afficher le résultat dans la sortie standard. En cas d'erreur (ouverture des fichiers, ou décodage), votre programme doit quitter avec un code d'erreur approprié (voir `test.sh` pour plus de détails).
* Vous devez aussi créer un Makefile avec une règle `code-barres` qui génère le programme du même nom, une règle `tests` qui compile le programme `tests.c` et une règle `clean` qui nettoie le dossier courant.

## Détails Partie 1.

Pour la première partie, uniquement le `code_v1` est utilisée. La variable `code_v1` est déclarée dans `types.h` et définie dans `types.c` (vous avez juste à inclure `types.h` pour pouvoir utiliser cette variable, en supposant que `types.c` est correctement compilé en `types.o` et que `types.o` est utilisé lors de la génération de l'éxecutable).

`code_v1.keys` est un tableau de `barkey_t` ou chaque element à deux champs: `code` la chaine représentant le code-barres et `key` la lettre décodée correspondante.
Par exemple `code_v1.keys[3].code` vaut `"# ##  "` et `code_v1.keys[3].key` vaut `C`

**Un code-barres commence et termine obligatoirement par un code séparateur**, correspondant au caractère `|`, qui se trouve dans le première élément du tableau `keys`. Pour le code v1 le code-barres commence et termine par `code_v1.keys[0].code`. 

**Pour le code V1, tous les codes, pour chaque caractères, ont une longueur `6`**.

Voici donc un exemple de code-barres (issue de `test-0/in`):
```
#### ##  # ##### #
```
b
Que l'on peut décomposer, en groupant les caracètres par groupe de 6:
```
key1: #### #
key2: #  # #
key3: #### #
```

En utilisant le tableau `code_v1.keys` on décode chaque clé séparément:
```
key1: #### # (== code_v1.keys[0].code, donc => '|')
key2: #  # # (== code_v1.keys[18].code, donc => 'R')
key3: #### # (== code_v1.keys[0].code, donc => '|')
```

Ce qui donne 
```
|R|
```

On voit que le code commence et termine bien par le code séparateur `|`. Le message décodé est donc 
```
R
```

Avec l'exemple `test-1/in`
```
#### #### # ##  #   ###   ### # #  ##### #
```

donne:
```
HELLO
```

car 
```
#### #'### # '##  # '  ### '  ### '# #  #'#### #
^|    ^H     ^E     ^L     ^L     ^O     ^|      
```

(ou les caractères `'` servent uniquement à illustrer le découpage).

La fonction parse doit retourné `PARSER_OK` en cas de succès, `PARSER_ERROR_WRONG_START` en cas de problème sur le séparateur de début (si la chaine ne commence pas par un séparateur), et `PARSER_ERROR_WRONG_END` ou `PARSER_ERROR_WRONG_CODE` en cas d'erreur pendant le décodage d'un caractère ou du caractère de fin (en fait on ne distingue pas les deux types d'erreurs).


## Partie 2

Lors de la lecture d'un code-barres, l'image peut être étirée, ce qui fait que la largeur de toutes les bandes est multipliée par un facteur.
Heureusement, grâce au code séparateur, l'étirement peut être facilement calculé car un code-barres commence toujours par 4 caractères `#` suivis d'un espace. Donc s'il y a 8 caractères `#` c'est que tout le code-barres est étirée d'un facteur 2, et on peut ainsi ignorer 1 caractère sur 2.

Exemple `test-4/in`:
```
########  ########  ##  ####    ##      ######      ######  ##  ##    ##########  ##
```

se décode en 
```
HELLO
```
en effet, chaque caractère est doublé et on peut donc considérer uniquement un caractère sur 2 pour retrouver le code donné précédement (`test-1/in`)
Après que l'étirement est détecté grâce au code séparateur (`########  ##` au lieu de `#### #`), on ne vérifira pas que la suite du code est effectivement bien dupliquée. 
**Attention l'étirement peut être plus grand** (exemple, `test-5/in`), mais c'est forcément un nombre entier.

## Partie 3

_Fair un commit / push avant de faire cette partie pour être sûr de ne pas perdre ce qui marchait avant. En effet cette partie nécessitera probablement de modifier plusieurs fonctions importantes._

Un autre code peut être utilisé: le code `code_v2`, aussi présent dans `types.h/types.c`. Ce code est à taille variable, c'est-à-dire que chaque caractère est codé avec des codes de différentes tailles.

Exemples:
```
"## #" -> 'A'
"##    #" -> 'D'
```

Le code séparateur est légèrement différent. Il commence aussi par `#### ` (ce qui permet de calculer l'étirement), mais ensuite contient un autre espace `####  `, au lieu de `#### #` pour le code v1.

Votre programme doit être capable de détecter la version du code grâce au code séparateur du début, et ensuite décoder le texte avec ce code.

