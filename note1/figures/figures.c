#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int note_max;
    int note_min;
    int somme;

} participant;


int how_many_min(int *notes,int note_min){
    int count =0;
    int rang=0;
    for(int i=0;i<10;i++){
        if(notes[i]==note_min){
            rang=i;
            count++;
        }

    }

    if(count==1)
        return rang;
    
    return -1;
}


//retourne -1 si une note max apparrait plusieurs fois, sinon donne le rang du juge
int how_many_max(int *notes,int note_max){
    return how_many_min(notes,note_max);
}


int main(void){


    int N =0;

    int jurys[10]={0,0,0,0,0,0,0,0,0,0};
    int rang_jury =0;
    int notes_temp[10];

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

            notes_temp[j] =0;
            scanf("%i",&notes_temp[j]);
            tab[i].somme+= notes_temp[j];

            if(notes_temp[j] >tab[i].note_max)
                tab[i].note_max= notes_temp[j];
            if(notes_temp[j] < tab[i].note_min)
                tab[i].note_min = notes_temp[j];

        }

        rang_jury = how_many_min(notes_temp,tab[i].note_min);
        if(rang_jury!=-1){
            jurys[rang_jury]++; 
        }

        rang_jury = how_many_max(notes_temp,tab[i].note_max);
        if(rang_jury!=-1){
            jurys[rang_jury]++; 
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

    char triche =0;
    int nb_triche = N%2==0 ? N/2 :(N+1)/2;

    FILE *f = fopen("log.txt","w");
    fprintf(f,"Nb partcipants = %i \n",N);
    fprintf(f,"Contenu de jurys : ");

    for(int i =0;i<10;i++){
        fprintf(f,"%i ",jurys[i]);
        if(jurys[i]>=nb_triche){
            triche=1;
            break;
        }

    }
    
    if(triche){
        printf("\nJury suspecté de triche : ");
        for(int i =0;i<10;i++){
            if(jurys[i]>=nb_triche)
                printf("%i ",i+1);

        }
    }
    fclose(f);

    free(tab);

    return 0;

}