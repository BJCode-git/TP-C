#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef enum Etat{
    OFF=0,
    ON=1
}Etat;

typedef struct II{
    Etat etat;
    Etat courant_sortie;
}II;

void print(II *i){
    if(i->etat == OFF)
        printf(" \t Etat : OFF \n");
    else
        printf(" \t Etat : ON \n");

    if(i->courant_sortie == OFF)
        printf(" \t Sortie : OFF \n");
    else
        printf(" \t Sortie : ON \n");
}

void modifier_etat_apres_claquement(II *i,Etat courant_recu){
    courant_recu = courant_recu;

    // Inversion après claquement si courant
    if(courant_recu == ON  && i->etat==ON){
        i->etat=OFF;
    }
    else if(courant_recu == ON  && i->etat==OFF){
        i->etat=ON;
    }

    // Modification courant 
    if(courant_recu  == ON && i->etat == ON)
        i->courant_sortie = ON;
    else if(courant_recu  == ON && i->etat == OFF)
        i->courant_sortie = OFF;
    

}

 typedef unsigned long long int ull;

int main(void){


    ull N =0;
    ull K =0;
    
    scanf("%llu",&N);
    scanf("%llu",&K);

    unsigned long long int mod = 1<<N;
    mod--;


    if(K!=0 && K%mod==0)
        printf("ON");
    else
        printf("OFF");
    
    
    /*
    
    II *tab=NULL;

    tab = (II*) malloc(N*sizeof(II));

    //initialisation des interrupteurs
    for(unsigned int i=0; i<N;i++){
        tab[i].etat= OFF;
        tab[i].courant_sortie = OFF;
    }

    //Etat courant_recu = ON;

    // succesion des étapes
    for(unsigned int k=0;k<K;k++){
        //printf("Claquement \n");
        for(unsigned int n=N-1; n>0;n--){
            modifier_etat_apres_claquement(tab+n,(tab+(n-1))->courant_sortie);
            //courant_recu = tab[n].courant_sortie;
        }
        //courant_recu = ON;
        modifier_etat_apres_claquement(tab,ON);
    }

    //printf("N = %llu \n", N);
    //print(&tab[N-1]);
    if(tab[N-1].courant_sortie==ON)
        printf("ON");
    else
        printf("OFF");


    free(tab);

    */
      
    return 0;
}