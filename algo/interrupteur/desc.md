## Interrupteur Intelligents
Crédit: Google.com

On suppose qu'on a disposition des Interrupteurs Intelligents (*II* pour faire court).
Un *II* à une entrée et une sortie.
Lorsqu'un *II* est dans l'état ON et qu'il reçoit du courant électrique en entrée, alors
l'appareil connecté en sortie reçoit du courant aussi. S'il est dans l'état OFF, le courant ne passe pas.
Lorsqu'il reçoit du courant électrique en entrée et qu'on claque des doigts, son état est inversé (ON s'il était OFF, et OFF s'il était ON).

Si un *II* ne reçoit pas de courant, son état est conservé, mais il ne réagit pas au claquement de doigts.

En voulant créer une girlande connectée intelligente, j'ai acheté `N` *II* que j'ai branché en série (l'entrée d'un *II* est branché sur la sortie du précédent),
et j'ai branché une lampe sur la sortie du Nème *II*.

Initiallement tous les *II* sont OFF.

Après avoir claqué des doigts *K* fois, la lampe sera-t'elle allumée ?


### Exemples

#### Exemple 1

Entrée :
```bash
1 0
```

Sortie :
```bash
OFF
```

#### Exemple 2

Entrée :
```bash
1 1
```

Sortie :
```bash
ON
```

#### Exemple 3

Entrée :
```bash
4 0
```

Sortie :
```bash
OFF
```

#### Exemple 4

Entrée :
```bash
4 47
```

Sortie :
```bash
ON
```