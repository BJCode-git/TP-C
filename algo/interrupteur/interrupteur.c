#include <stdlib.h>
#include <stdio.h>
//#include "interrupteur.h"



 typedef long long int ull;

 ull power(ull x,ull n){
    if (n==0)
        return 1;
    else
        return x*power(x,n-1);
 }

 ull reste_division(ull d, ull k){


    while(d>=k){
        d -=k;
    }

    if( d< 0)
        d =-d;

    return d;
 }

int main(void){


    ull N =0;
    ull K =0;
    
    scanf("%lli",&N);
    scanf("%lli",&K);

    ull mod = power(2,N)-1;

    /*
    unsigned long long int mod = 1<<N;
    mod--;*/


    if(K!=0 && reste_division(K,mod)==0)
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