#ifndef COPY_HEADER
#define COPY_HEADER
#include <stdlib.h>
#include <string.h>
//#include "tps_unit_test.h"

void copy(char *ch1, char **ch2){
    if(ch1==NULL){
        free(ch2);
        ch2=NULL;
        return;
    }

    int n=0;
    while(ch1[n]!='\0'){
        n++;
    }

    ch2 = (char **) malloc(sizeof(char*));
    if (ch2 == NULL)
        return;
    
    ch2[0]= (char *) malloc(sizeof(char)*(n+1));

    if(ch2[0]==NULL){
        free(ch2);
        ch2=NULL;
        return;
    }

    ch2[0][n] ='\0';

    for(int i=0;i<n;i++){
        ch2[0][i]=ch1[i];
    }
    

}

#endif