#include <stdlib.h>
#include <stdio.h>
//#include "interrupteur.h"


 typedef  long long int ull;

 
int main(void){


    ull N = 0;
    ull K = 0 ;
    
    
    scanf("%lli",&N);
    scanf("%lli",&K);
    

    ull mod = 1<<  N;
    mod--;

    if(N==1 && K==1 )
        printf("ON");
    else if(K!=0 && mod!=0 && K%mod==0)
        printf("ON");
    else
        printf("OFF");

    //fclose(fichier);
      
    return 0;
}

/* Méthode mathématiques
    ull mod = 1<< N;
    mod--;


    if(K!=0 && K%mod==0)
        printf("ON");
    else
        printf("OFF");
*/

/* Alternative

     typedef enum Etat{
    OFF=0,
    ON=1
}Etat;

void switch_courant(Etat *courant){
    if(*courant==OFF)
        *courant=ON;
    else
        *courant=OFF;
}

void allume_interrupteur(Etat courant_entree, ull *dernier_interrupteur_actif, ull nb_interrupteur){
    if(courant_entree==OFF)
        return;
    else if(nb_interrupteur==*dernier_interrupteur_actif)
        *dernier_interrupteur_actif = 0;
    else
        (*dernier_interrupteur_actif)++;

}

    ull mod = 0;

    if(K==0){
        printf("OFF");
        goto end;
    }
        

    mod = 1<<N;
    mod--;
    K=K%mod;

    if(K==0){
        printf("ON");
        goto end;
    }

    ull dernier_interrupteur_actif=0;
    Etat courant = OFF;

    for(ull k=0;k<K;k++){
        switch_courant(&courant);
        allume_interrupteur(courant,&dernier_interrupteur_actif,N);
        
    }

    
    if(courant==ON && dernier_interrupteur_actif == N)
        printf("ON");
    else 
        printf("OFF");

    end:

    */


/* Méthode naive
    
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