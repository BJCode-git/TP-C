#include <stdlib.h>
#include <stdio.h>

int main(int argc, char **kwarg){

    if(argc!=2)
        return 1;

    int t = atoi(kwarg[1]);
    short *tab=NULL;

    if(t <0){
        printf("Mauvais argument. Vous devez entrer un nombre entier strictement positif\n");
        return 1;
    }

    //t--;
    if( t==1){
        printf("1\n");
        goto end;
    }
    else if (t==2)
    {
         printf("2\n");
         goto end;
    }
    

    tab = (short *) (calloc(t,sizeof(short)));
    tab[0]=1;
    tab[1]=2;
    for(int i=2;i<t;i++){
        tab[i]=tab[i-1]+tab[i-2];
    }

    printf("%i",tab[t-1]);

    end:
    return 0;
}