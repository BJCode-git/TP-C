#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "generer-plaque.h"

void print_8bit(unsigned char x){
     int i=0;
    for (i = (sizeof(char) * 5) - 1; i >= 0; i--)
    {
       putchar(x & (1u << i) ? '1' : '0');
    }
    printf("\n");
 
}
// Trouve le decalage modulo 26
int trouve_decalage(char lettre_origine,char lettre_transformee){
        lettre_transformee-='a';
        lettre_origine-='a';

    if(lettre_origine>lettre_transformee)
        return lettre_origine -lettre_transformee;
    else
        return 26-lettre_transformee+lettre_origine;
}

void genere_plaque_initiale(char *plaque, char *prenom, int prenom_l, char *nom, int nom_l){
    int i = 0;
    for(; i < prenom_l&& i < 12; i++){
        plaque[i] = tolower(prenom[i]);
    }
    for(; i < prenom_l + nom_l && i < 12; i++){
        plaque[i] = tolower(nom[i-prenom_l]);
    }
    for(; i < 12; i++){
        plaque[i] = 'a' + i; 
    }
    plaque[12] = '\0';
}

unsigned long long quick_resolve(char *plaque, char *plaque_desiree, int plaque_desiree_l){
    unsigned long long n=0;

    for(int i = 0; i < plaque_desiree_l && i<12; i++){

        int decalage = trouve_decalage(plaque_desiree[i],plaque[i]);

        //permet de retourner à la valeuriamthebest avant modulo 27 si i le décalage est inférieur ou égale à l'indice
        if(decalage<=i)
            decalage+=27;

        n += (((unsigned long long)(decalage -1 -i) )& 0X1F) << ((i) * 5);
        //printf("\t %c ->  decalage : %i \n",plaque_desiree[i],decalage - 1 - i  );
            
    }

    if(plaque_desiree_l!=12)
	    n+= ((unsigned long long) 26-plaque_desiree_l) << (plaque_desiree_l * 5);
    
    return n;
}

unsigned long long brut_resolve(char *plaque, char *plaque_desiree, int plaque_desiree_l){
    unsigned long long test=0;
    unsigned long long n=0;

    for(int i = 0; i <= plaque_desiree_l && i<12; i++){
        int decalage = 0;
        int decalage_mod = 0;
        for(test=0;test<=0X1F;test++){

            decalage = 1 + i + test;
            
            decalage_mod = decalage % 27;
            if(plaque_desiree[i] == decalerCaractere(plaque[i], decalage_mod))
            {
                break;
            }
            else if(decalage_mod==0 &&  i==plaque_desiree_l){
                break;
            }
        }
        //printf("\t %c ->  decalage brut : %i || decalage mod : %i \n",plaque_desiree[i],decalage - 1 - i ,decalage_mod- 1 - i );
        
        //print_8bit(test);
        n+=(((unsigned long long) test)<<(i*5));
        
    }
    return n;
}


int main(int argc, char **argv){

	if(argc!=4)
		return 1;

	char plaque[13], *prenom= argv[1], *nom = argv[2], *plaque_desiree=argv[3];
	int prenom_l = strlen(argv[1]), nom_l = strlen(argv[2]),plaque_desiree_l=strlen(argv[3]);
    

    genere_plaque_initiale(plaque,prenom,prenom_l,nom,nom_l);

    //printf("quick_resolve : %llu\n", quick_resolve(plaque,plaque_desiree,plaque_desiree_l));
    //printf("brut_resolve : %llu\n", brut_resolve(plaque,plaque_desiree,plaque_desiree_l));
    printf("%llu\n", quick_resolve(plaque,plaque_desiree,plaque_desiree_l));
    //printf("%llu\n", brut_resolve(plaque,plaque_desiree,plaque_desiree_l));

	return 0;
}