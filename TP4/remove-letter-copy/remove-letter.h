#ifndef RML
#define RML

#include <stdlib.h>
#include <stdio.h> 

//char* removeLetter(char *s, char c);

char* removeLetter(char *source, char c){

    if(source==NULL)
        return NULL;


    unsigned int i=0,j=0;
    unsigned int n=0;

    char *retour=NULL;

    while(source[i]!='\0'){
        if(source[i]!=c)
            n++;
        i++;
    }

    retour = (char *) malloc(7);


    if(retour == NULL)
        return NULL;

    retour[n-1]='\0';

    i=0; j=0;


     while(source[i]!='\0'){
        //printf("source[%i] = %c",i,source[i]);
        if(source[j]!=c){
            retour[j]=source[i];
            j++;
        }
        i++;
    }
    

    printf("entree : %s et %c \n",source,c);
    printf("sortie : %s , avec n = % i \n",retour,n);

    return retour;

}

#endif