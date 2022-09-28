#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MAX_LENGTH 75

typedef struct moteurs_recherche{
    char * nom;
    unsigned int derniere_occurence;
} moteurs_recherche;

unsigned int recherche_et_incremente(char* nom, unsigned int position,moteurs_recherche *tab, unsigned int taille){
    for(unsigned int i=0; i<taille;i++){
        if(strcmp(nom,tab[i].nom)==0){
            tab[i].derniere_occurence=position;
            //printf("\t occurence de %s augmenté : %u \n ", tab[i].nom, tab[i].occurences);
            return i;
        }
    } 
    return 0;   
}

long int recherche_min_derniere_occ(moteurs_recherche *tab, unsigned int taille_tab,unsigned int *tab_recherches,unsigned int n_recherches,unsigned int *compteur){
    
    unsigned int min = n_recherches-1;
    long int i = 0;
    unsigned int nb_moteurs_trouves = 0;
    unsigned int indice_moteur_min = 0;

    for(unsigned int i=0; i< taille_tab;i++){

        

        if(tab[i].derniere_occurence < min){
            min = tab[i].derniere_occurence;
            indice_moteur_min = i;

        }

        tab[i].derniere_occurence=n_recherches;
    }

    if(min==0)
        return 0;


    (*compteur)++;
    
    for( i = min;i>0;i--){

        if(tab[tab_recherches[i]].derniere_occurence==n_recherches){

            tab[tab_recherches[i]].derniere_occurence = i;
            nb_moteurs_trouves++;

        }

        if(nb_moteurs_trouves == taille_tab)
            break;
    }

    /*
    if(i==0 && tab_recherches[0] == indice_moteur_min)
        (*compteur)++;
    */
   
    return i;
}

int main(void){

    unsigned int n_moteurs = 0;
    moteurs_recherche *tab;

    scanf("%u", &n_moteurs);

    tab = (moteurs_recherche*) malloc(n_moteurs*sizeof(moteurs_recherche));

    char *buffer;
    char temp;
    scanf("%c",&temp);
    int taille=MAX_LENGTH;

    //lecture des moteurs de recherche
    for(unsigned int i=0;i<n_moteurs;i++){
        buffer = (char *) malloc(MAX_LENGTH*sizeof(char));
        
        fgets(buffer,MAX_LENGTH,stdin);

        taille = strlen(buffer)+1;
        tab[i].nom = (char*) malloc(taille*sizeof(char));
        strcpy(tab[i].nom,buffer);

        free(buffer);

        tab[i].derniere_occurence = 0;
        //printf("nom %i : %s; taille %i \n",i,tab[i].nom,taille);
    };

    //printf("Moteurs OK\n");

    unsigned int n_recherche = 0;
    scanf("%u",&n_recherche);

    unsigned int *tab_recherches = NULL;
    tab_recherches = (unsigned int *) calloc(n_recherche,sizeof(unsigned int));
    //printf("nb recherches : %u \n",n_recherche);

    scanf("%c",&temp);
    char *nom = NULL;


    // lecture des recherches et construction du tableau des recherches
    for(unsigned int i=0; i<n_recherche;i++){
        buffer = (char *) malloc(MAX_LENGTH*sizeof(char));
        //scanf("%c",&temp);
        fgets(buffer,MAX_LENGTH,stdin);

        taille = strlen(buffer)+1;
        nom = (char*) malloc(taille*sizeof(char));
        strcpy(nom,buffer);

        //printf("nom : %s ; taille %i \n",nom,taille);
        //printf("nom : %s \n",nom);

        tab_recherches[i]=recherche_et_incremente(nom,i,tab,n_moteurs);
        
        free(nom);free(buffer);

    }

    //printf("Recherches stockées OK \n");

    unsigned int compteur=0;
    //printf("\n recherche_min_derniere_occ retour = %u \n",recherche_min_derniere_occ(tab,n_moteurs,tab_recherches,n_recherche));
    while(recherche_min_derniere_occ(tab,n_moteurs,tab_recherches,n_recherche,&compteur)!=0){
 
    }
    printf("%u",compteur);

    for(unsigned int i=0; i<n_moteurs;i++){

        //printf("nom %i : %s; occurence %i \n",i,tab[i].nom,tab[i].occurences);
        free(tab[i].nom);

    }

    free(tab);
    free(tab_recherches);

    return 0;
}