#ifndef RML
#define RML

#include <stdlib.h>
#include <stdio.h> 
#include <string.h>

//char* removeLetter(char *s, char c);

char* removeLetter(const char *source, char c){

    if(source==NULL)
        return NULL;

    FILE *f=fopen("log.txt","a");
    unsigned int j=0;
    unsigned int n=0,ns = strlen(source);

    char *retour=NULL;

    for(unsigned int i=0;i<=ns;i++){
        if(source[i]!=c)
            n++;
    }

    retour = (char *) malloc(n*sizeof(char));


    if(retour == NULL)
        goto end;


    j=0;
    for(unsigned int i=0;i<=ns;i++){
        fprintf(f,"source[%i] = %c",i,source[i]);
        if(source[i]!=c){
            retour[j] =0;
            retour[j]=source[i];
            j++;
        }
    }

    /*
    if(ns!=strlen(retour)){
        free(retour);
        retour=NULL;
        goto end;
    }*/

    fprintf(f,"entree : %s et %c , taille=%u \n",source,c,ns);
    fprintf(f,"sortie : %s , avec n = % i et len =%lu \n \n",retour,n,strlen(retour));

end:
    fclose(f);
    return retour;

}

#endif