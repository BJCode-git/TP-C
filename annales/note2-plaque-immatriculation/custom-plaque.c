#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "generer-plaque.h"


void print_8bit(unsigned char x){
     int i=0;
    for (i = (sizeof(char) * 8) - 1; i >= 0; i--)
    {
       putchar(x & (1u << i) ? '1' : '0');
    }
    printf("\n");
 
}


int trouve_decalage(char lettre_transformee, char lettre_origine)
{
    int d = lettre_transformee  - lettre_origine;
    d = d<0 ? -d : d;
    
   if( lettre_origine + d - 'a'> 26){
       return ('z' - (lettre_origine) + lettre_transformee -'a'+1);
   }
   else 
    return d;
}


void genere_plaque_initiale(char *plaque, char *prenom, int prenom_l, char *nom, int nom_l){
    int i = 0;
    for(; i < prenom_l&& i < 12; i++)
    {
        plaque[i] = tolower(prenom[i]);
    }
    for(; i < prenom_l + nom_l && i < 12; i++)
    {
        plaque[i] = tolower(nom[i-prenom_l]);
    }
    for(; i < 12; i++) // caractères arbirtraires pour obtenir 12 caractères.
    {
        plaque[i] = 'a' + i; 
    }
    plaque[12] = '\0';
}

unsigned long long quick_resolve(char *plaque, char *plaque_desiree, int plaque_desiree_l){
    unsigned long long n=0;

    for(int i = 0; i < plaque_desiree_l && i<12; i++){
        int decalage = trouve_decalage(plaque_desiree[i],plaque[i]);
        //printf("decalage : %i \n",decalage);
        if(decalage!=0){
            n += (((unsigned long long)(decalage -1 -i) )& 0X1F) << ((i) * 5);
            printf("\t %c -> ",plaque_desiree[i]);
            //print_8bit((unsigned char) ((decalage -1 -i) & 0X1F ));
        }
        else{
              n += (((unsigned long long)(27 -2 -i) )& 0X1F) << ((i) * 5);
            printf("\t %c -> ",plaque_desiree[i]);
            //print_8bit((unsigned char) ((27 -2 -i) & 0X1F ));
        }
        printf("decalage brut : %i || decalage mod : %i \n",decalage,decalage%27);
    }

    printf("\t fin -> ");
	n += ((unsigned long long) 27-1-plaque_desiree_l) << (plaque_desiree_l * 5);
    //print_8bit((unsigned long long) 27-1-plaque_desiree_l);
    //printf("generer-plaque %s %s %llu",prenom,nom,n);
    return n;
}

unsigned long long brut_resolve(char *plaque, char *plaque_desiree, int plaque_desiree_l){
    unsigned long long test=0;
    unsigned long long n=0;
    for(int i = 0; i <= plaque_desiree_l && i<12; i++){
        int decalage = 0;
        for(test=0;test<=0X1F;test++){

            decalage = 1 + i + test;
            //printf("%c %lli %i\n", plaque[i], ( (n>>(i*5)) & 0X1F ), decalage);
            
            //decalage %= 27;
            if(plaque_desiree[i] == decalerCaractere(plaque[i], decalage%27))
            {
                break;
            }
            else if(decalage %27==0 &&  i==plaque_desiree_l){
                break;
            }
        }
        //printf("\t %c -> ",plaque_desiree[i]);
        //printf("decalage brut : %i || decalage mod : %i \n",decalage,decalage%27);
        
        //print_8bit(test);
        n+=(((unsigned long long) test)<<(i*5));
        
    }
    //n += ((unsigned long long) 27-1-plaque_desiree_l) << (plaque_desiree_l * 5);
    return n;
}


int main(int argc, char **argv){

	if(argc!=4)
		return 1;

	char plaque[13], *prenom= argv[1], *nom = argv[2], *plaque_desiree=argv[3];
	int prenom_l = strlen(argv[1]), nom_l = strlen(argv[2]),plaque_desiree_l=strlen(argv[3]);
    
    //unsigned long long n=0;
    //printf("Entree : \"%s\" \"%s\" \"%s\"\n",prenom,nom,plaque_desiree);

    genere_plaque_initiale(plaque,prenom,prenom_l,nom,nom_l);
    //printf("Plaque initiale : \"%s\"\n",plaque);

	
    //printf("quick_resolve : %llu\n", quick_resolve(plaque,plaque_desiree,plaque_desiree_l));
    //printf("brut_resolve : %llu\n", brut_resolve(plaque,plaque_desiree,plaque_desiree_l));
    printf("%llu\n", brut_resolve(plaque,plaque_desiree,plaque_desiree_l));

	return 0;
}