# Concours de Figures

Le nom de votre fichier source doit être `figures.c`.


Les enseignants de TPS participent à une compétition de gymnastique. Ils sont notés par un jury composé de 10 étudiants experts dans le domaine.

Lorsqu'un enseignant réalise sa figure, il reçoit 10 notes allant de 0 à 10 (compris). Les 2 notes extrèmes sont éliminées (une note maximum et une note minimum) et les 8 notes restantes sont additionnées pour obtenir la note finale.

Votre programme prend en entrée le nombre N de participants suivi de N lignes, chacune contenant les 10 notes d'un participant. Votre programme doit afficher la note finale de chaque participant, sur des lignes différentes. 
A la fin, votre programme doit afficher la note moyenne de tous les participants et sur la ligne suivante le numéro du participant ayant obtenu la meilleure note (le vainqueur). Le numéro du participant est son rang dans l'ordre de passage (commençant à 1).

Cela n'arrivera pas dans les premiers tests, mais ensuite, si plusieurs participants ont la même meilleure note, vous devez afficher sur la même ligne tous les numéros des vainqueurs ex-aequo séparés par un espace.

Une fois ce programme réalisé, vous pourrez l'améliorer afin qu'il affiche ensuite les potentiels membres du jury suspectés de triche. Un membre du jury est suspecté de triche s'il a donné, seul, une note extrême à au moins la moitié des participants (s'il n'est pas le seul à avoir donné une note extrême à un participant, celle-ci n'est pas comptabilisée à sa charge, par exemple si tous les membres du jury donnent 5, tous les membres ont donné des notes extrêmes, mais ce n'est pas décompté dans cette moitié de notes "problématiques").


# Exemples

## Exemple 1

### Entrée

```
3
5 5 5 5 5 5 5 5 5 5
0 0 0 0 0 0 0 0 0 0
10 10 10 10 10 10 10 10 10 10
```


### Sortie

```
40
0
80
40.000000
3
```
Le premier participant a obtenu la note 40, ce qui correspond à 8 fois la note 5. Le deuxième participant a obtenu la note 0, ce qui correspond à 8 fois la note 0. Le troisième participant a obtenu la note 80, ce qui correspond à 8 fois la note 10. La note moyenne est 40. Le vainqueur est le troisième participant.

## Exemple 2

### Entrée

```
3
0 4 5 5 5 5 5 5 9 5
4 4 5 5 5 5 5 5 5 9
5 5 5 5 5 5 5 5 5 5
```

### Sortie
    
```
39
39
40 
39.333333
3
```

Les deux premiers participants ont obtenu la note 39, ce qui correspond à 7 fois la note 5 plus une fois la note 4. Le troisième participant a obtenu la note 40, ce qui correspond à 8 fois la note 5. La note moyenne est 39.5. Le vainqueur est le troisième participant.


## Exemple 3

### Entrée

```
3
0 4 5 5 5 5 5 5 9 5
5 4 5 5 5 5 5 5 5 9
5 5 5 5 5 5 5 5 5 5
```

### Sortie
    
```
39
40
40 
39.666667
2 3
```

Exemple similaire au précédent, mais cette fois il y a deux vainqueur ex-aequo.


## Exemple 4

### Entrée

```
3
0 4 5 5 5 5 5 5 5 9
4 4 5 5 5 5 5 5 5 9
5 5 5 5 5 5 5 5 5 5
```

### Sortie
    
```
39
39
40 
39.333333
3
Jury suspecté de triche : 10
```

Le jury numéro 10 (le dernier) à donné la note extrême de 9 à deux participants. Il est donc suspecté de triche. Dans les exemples précédents, il n'y avait pas de jury suspecté de triche, soit car ce n'est pas le même jury qui a donné une note extrême aux participants, soit car il n'était pas le seul (jury numéro 1 dans l'exemple précédent à donner la note minimum pour le premier participant, mais n'était pas le seul à donner une note minimum pour le deuxième participant).
