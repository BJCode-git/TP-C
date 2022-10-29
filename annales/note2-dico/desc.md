# Recherche dans un dictionnaire

Vous devez créer un programme `search` qui prend en argument de ligne de commande un mot et qui cherche si ce mot existe dans le dictionnaire fourni.

Le dictionnaire est le fichier `liste.de.mots.francais.frgut.txt` une liste de 336531 mots (un mot par ligne) réalisé par Christophe Pallier. Attention, il est possible que le fichier texte utilise comme fin de ligne deux caractères "\r\n" au lieu du simple "\n". Une méthode rapide pour supprimer automatiquement les caractères de fin de ligne d'une chaine de caractères `ligne` est d'utiliser l'instruction suivante:
```c
ligne[strcspn(ligne, "\r\n")] = '\0';
```

En cas de problème votre programme devra quitter avec un code égale à 1.
Attention, si le mot recherché n'existe pas, cela n'est pas considéré comme une erreur!

Si le mot existe, votre programme devra afficher `Le mot "MOT" existe.` où `MOT` est remplacé par le mot recherché.

Si le mot n'existe pas, vous devez afficher les 10 premiers mots du dictionnaire qui commence par le mot demandé, et afficher, s'il y a lieu, le nombre de mots supplémentaires (sans les afficher) qui commence par le mot demandé.

Si aucun mot de commence par le mot demandé, vous devez afficher `Le mot "MOT" n'existe pas.` où `MOT` est remplacé par le mot recherché.

### Exemples
#### Exemple 1:

```bash
$ ./search a
Le mot "a" existe.
```

#### Exemple 2:

```bash
$ ./search programmaphobie
Le mot "programmaphobie" n'existe pas.
```

#### Exemple 3:

```bash
$ ./search programmation
Le mot "programmation" existe.
```

#### Exemple 4:

```bash
$ ./search programmat
programmateur
programmateurs
programmation
programmations
programmatrice
programmatrices
```

#### Exemple 5:

```bash
$ ./search program
programma
programmable
programmables
programmai
programmaient
programmais
programmait
programmâmes
programmant
programmas
et 41 autres mots.
```
