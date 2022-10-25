#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ul;
enum bool{
    false=0,
    true=1
};

int main(void){

    char ligne[1000];
    ul ouvrante=0, fermante=0;
    enum bool  quit =false;
    size_t l = 0,  i_last_fermante=0;
    remove("log.txt");
    FILE *f=fopen("log.txt","a");
    int indice_ligne=0;

    fprintf(f,"\n *** Nouvelle execution *** \n");
    while (!quit)
    {
        if(fgets(ligne,100,stdin)==NULL)
            break;
        
        l = strlen(ligne);
        fprintf(f,"ligne lu : %s \n",ligne);

        for(size_t i=0;i<=l;i++){

            if(ligne[i]=='{'){
                ouvrante++;
                fprintf(f,"{ : ligne %i , position : %lu \n",indice_ligne,i);
            }
            else if(ligne[i]=='}'){
                fermante++;
                i_last_fermante = i;
                fprintf(f,"} : ligne %i , position : %lu \n",indice_ligne,i);
            }

            if(fermante>ouvrante){
                printf("%s\n",ligne);
                for (size_t i = 0; i < i_last_fermante; i++)
                {
                    putchar(' ');
                }
                
                printf("^ cette accolade fermante est en trop.\n");
                fprintf(f,"Nb ouvrantes = %lu , nb fermantes = %lu \n\n",ouvrante,fermante);
                quit = true;
                break;
            }

        }
        //fgetc(stdin);
        if(feof(stdin))
            quit = true;
        indice_ligne++;
    }

    if(ouvrante > fermante){
        printf("Il manque au moins un accolade ouvrante.\n");
    }


    fclose(f);
    return 0;
}