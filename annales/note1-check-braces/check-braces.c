#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ul;

int main(void){

    char ligne[1000];
    ul ouvrante=0, fermante=0;
    size_t l = 0, i_last_ouvrante=0;

    while (!feof(stdin))
    {
        fgets(ligne,1000,stdin);
        l = strlen(ligne);

        for(size_t i=0;i<=l;i++){

            if(ligne[i]=='{'){
                ouvrante++;
                i_last_ouvrante = i;
            }
            else if(ligne[i]=='}')
                fermante--;

            if(fermante>ouvrante){
                printf("%s\n",ligne);
            }

        }
        /* code */
    }

    if(ouvrante > fermante){
         printf("%s\n",ligne);
    }
    
}