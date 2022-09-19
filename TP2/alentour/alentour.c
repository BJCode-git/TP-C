#include <stdio.h>
#include <stdlib.h>

/*

# Alentour

Vous vous trouvez sur une route et vous avez une carte qui vous indique les villages se trouvant sur cette route. Vous aimeriez savoir combien de village se trouve à moins de 50km de votre position.

### Ce que doit faire votre programme

Votre programme doit d'abord lire un entier décrivant votre position actuelle sur la route, sous la forme d'un nombre de kilomètres par rapport au début de la route.
Ensuite, il doit lire un entier donnant le nombre de villages. Pour chaque village, il doit lire un entier décrivant la position de ce village le long de cette même route.
Votre programme doit alors afficher le nombre de villages qui se trouvent à une distance inférieure ou égale à 50 km de votre position actuelle.

### Exemple

entrée :
```
120
5
30
113
187
145
129
```
sortie :
```
3
```

*Commentaires : *

Vous êtes à la position 120 et il y a donc trois villages à moins de 50 km : ceux aux positions 113, 145 et 129. Les deux autres villages sont trop lointains.

*/

int main(void){

    int position = 0, a = -50, b= 50,
                   nb_villages = 0,
                   nb_proches = 0,
                   *villages = NULL;
    //printf("\n Variables initialisées \n");

    scanf("%i",&position);
    a+=position;
    b+=position;
    scanf("%i", &nb_villages);

    //printf("\n Tentative d'allocation \n");
    villages = (int*) malloc(nb_villages*sizeof(int));
    //printf("\n Mémoire allouée \n");

    for(int i=0;i<nb_villages;i++)
        scanf("%u",&villages[i]);
        //scanf("%u",villages+sizeof(int)*i);

    for(int i=0;i<nb_villages;i++){
        
        if(a <= villages[i] && villages[i] <= b)
            nb_proches++;

    }

    printf("%i",nb_proches);
    //printf("\n tentative de libération \n");

    free(villages);

    return 0;
}