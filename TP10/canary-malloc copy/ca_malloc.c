#include "ca_malloc.h"

char canary='c';

void* ca_malloc(int n){
    //printf("%i\n",n);
    char* tab=malloc(n+18);
	printf(" n= %i \n",n);

    if(tab==NULL){
        return NULL;
    }
    if(n<=15){ //Si n peut être codé sur 4bits

        tab[0]=n;
        tab[1]=0;

    } else {
    
        tab[0]=n/2; //On stocke dans le malloc la longueur du tableau. (sizeof(int) vaut 2 sur 16bits et 4 sur 32bits).
        tab[1]=n/2; //Lorsque le nombre a stocké ne peut pas l'être sur un bit. (dans test_error2 : n = 4*sizeof(int) donc à 404 qui ne peut pas être codé sur 4bits)

        //On le code alors sur 8bits 
        //202 (ie n/2) est -54
    }

    // printf("%i\n",tab[0]);
    // printf("%i\n",tab[1]);

    for(int i=2;i<10;i++){
        tab[i]=canary;
    }

    tab=tab+10+n;

    for(int i=0; i<8;i++){
        tab[i]=canary;
    }

    tab=tab-n;

    return tab;
}


void ca_free(void* tab_temp){

    char* tab = tab_temp;

    size_t n = *((size_t *) tab_temp-8);  //PROBLEME : Dans test_erreur2 n vaut -108
    printf("%lu\n",n);

    //Canaray de gauche
    for(int i=1;i<9;i++){

        if(tab[-i]!=canary){
            tab=tab-10;
            free(tab);
            fprintf(stderr,"Erreur\n");
            return;
        }
    }

    tab=tab+n;

    //Canary de droite
    for(int i=0;i<8;i++){

        if(tab[i]!=canary){
            tab=tab-n-10;
            free(tab);
            fprintf(stderr,"Erreur\n");
            return;
        }
    }

    tab=tab-n-10;
    free(tab);
    return;
}