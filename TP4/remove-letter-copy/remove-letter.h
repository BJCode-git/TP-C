#ifndef RML
#define RML

#include <stdlib.h>
#include <stdio.h> 
#include <string.h>

//char* removeLetter(char *s, char c);

char* removeLetter(const char *s, const char c){

    if(s==NULL)
        return NULL;


    unsigned int i=0,j;
    unsigned int n=0;

    char *retour=NULL;

    while(s[i]!='\0'){
        if(s[i]!=c)
            n++;
        i++;
    }

    retour = (char *) malloc(n*sizeof(char));


    if(retour == NULL)
        return NULL;

    retour[n]='\0';

    i=0; j=0;
    
     while(s[i]!='\0' && retour[j]!='\0'){
        //printf("s[%i] = %c",i,s[i]);

        if(s[j]!=c){
            retour[j]=s[i];
            j++;
        }
        i++;
    }
    

    printf("entree : %s et %c \n",s,c);
    printf("sortie : %s , avec n = % i, taille = %lu \n",retour,n,strlen(retour));

    return retour;

}

#endif