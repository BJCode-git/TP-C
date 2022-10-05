#ifndef COPY_HEADER
#define COPY_HEADER
#include <stdio.h>
#include <string.h>
//#include "tps_unit_test.h"

void copy(const char *ch1, char **ch2){
    
    char **str2=ch2;
    FILE *f= fopen("log.txt","a");
    //ch2 =NULL;
    

    if(ch1==NULL){
        ch2 =NULL;
        goto end;
    }
    
    int n=strlen(ch1);

    fprintf(f,"Entree : %s \n",ch1);
    fprintf(f,"Taille entree : %i \n",n);

    /*
    ch2 = (char **) malloc(sizeof(char*));
    fprintf(f,"CH2 alloué \n");
    if (ch2 == NULL)
        goto end;
    */
    
    *ch2=NULL;
    *ch2= (char *) malloc((n+1)*sizeof(char));
    fprintf(f,"CH2[0] alloué \n");

    if(*ch2==NULL){
        ch2=NULL;
        goto end;
    }
    
    
    
    //fprintf(f,"Taille copie : %lu \n",strlen(ch2[0]));

    for(int i=0;i<=n;i++){
        
        (*ch2)[i]=0;
        (*ch2)[i]=ch1[i];
        fprintf(f,"\t valeur de ch1[%i] = %i \n",i,ch1[i]);
    }
    for(int i=0;i<=n;i++){
        fprintf(f,"\t valeur de ch2[%i] = %i \n",i,ch2[0][i]);
    }
    //ch2[0][n-1] ='\0';
    fprintf(f,"Taille copie : %lu \n",strlen(ch2[0]));

    fprintf(f,"Sortie : %s \n",ch2[0]);

    if(0==strcmp(ch1,ch2[0]))
        fprintf(f,"Comparaison  : FALSE \n");
    else
        fprintf(f,"Comparaison  : TRUE \n");

    if(0==strcmp(ch1,*str2))
        fprintf(f,"Comparaison2  : FALSE \n");
    else
        fprintf(f,"Comparaison2  : TRUE \n");
    
    
    

end:
    fprintf(f,"\n\n");    
    fclose(f);
}

#endif