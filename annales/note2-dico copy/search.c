#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define taille_max 50

int main(int argc, char * argv[]){
    if(argc !=2) return 1;
    char w1[taille_max];
    char w2[taille_max];
    char * ptr;
    int n = strlen(argv[1]);
    for(int i = 0; i<n;i++){
        w2[i]=argv[1][i];
    }
    w2[n]='\0';
    FILE * file;
    //liste.de.mots.francais.frgut.txt 
    file = fopen("liste.de.mots.francais.frgut.txt","r");
    if(file == NULL){
        printf("Ouverture dico impossible");
        return 1;
    }

    while((fgets(w1,taille_max,file)) != NULL){
        ptr = strpbrk(w1, "\r\n");
        if(ptr)
        {
            *ptr = '\0';
        }
        if(strcmp(w1,w2) == 0){
            printf("Le mot \"%s\" existe.\n",w2);
            return 0;
        }
    }
    printf("Le mot \"%s\" n'existe pas.\n",w2);
    return 0;
}