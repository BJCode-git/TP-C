#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int note_max;
    int note_min;
    int somme;

} participant;


int main(void){


    int N =0;
    participant *tab = NULL;

    scanf("%i",&N);
    tab = (participant *) malloc(N*sizeof(participant));

    int somme_max = 0;
    double moyenne = 0;

    for(int i = 0; i< N; i++){
        tab[i].note_min = __INT_MAX__;
        tab[i].note_max = -1;
        tab[i].somme = 0;

        for(int j=0; j<10;j++){

            int note =0;
            scanf("%i",&note);
            tab[i].somme+= note;

            if(note >tab[i].note_max)
                tab[i].note_max= note;
            if(note < tab[i].note_min)
                tab[i].note_min = note;

        }

        tab[i].somme-= (tab[i].note_max + tab[i].note_min);
        moyenne+= tab[i].somme;

        if(tab[i].somme > somme_max)
            somme_max = tab[i].somme;
    }

    moyenne/= N;

    // Affichage note de chacun
    for(int i = 0; i< N; i++){
        printf("%i\n",tab[i].somme);
    }

    // Affichage moyenne et somme max
    printf("%F\n",moyenne);

    // affichage rang
    for(int i = 0; i< N; i++){
        if(tab[i].somme == somme_max)
            printf("%i ",i+1);
    }


    free(tab);

    return 0;

}