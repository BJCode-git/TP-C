#ifndef INTERRUPTEUR
#define INTERRUPTEUR
#include <stdio.h>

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

#endif