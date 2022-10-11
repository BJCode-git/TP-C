#ifndef STUDENT 
#define STUDENT
#include<string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct student_t
{
    char *name;
    short birth_year;
    long long int id;
}student_t;


student_t* initTabOfStruct(size_t s,char **names, short* birth_years,long long int * id ){
    student_t *tab= (student_t *) malloc(s*sizeof(student_t));
    if(tab==NULL)
        return NULL;

    size_t i=0;
    char erreur =0;

    for(i=0;i<s;i++){

        tab[i].birth_year = birth_years[i];
        tab[i].id = id[i];

        tab[i].name = (char*) malloc((strlen(names[i])+1)*sizeof(char)); 
        if(tab[i].name==NULL){
            erreur =1;
            break;
        }
            
        strcpy(tab[i].name,names[i]);

    }

    if(erreur){
        for(size_t j=0;j<i;j++){
            free(tab[j].name);

        }
        free(tab);
        return NULL;
    }

    return tab;
}

void freeTabOfStruct(size_t s, student_t* tab){
    if(tab ==NULL)
        return;

    for(size_t j=0;j<s;j++){
            if(tab[j].name!=NULL)
                free(tab[j].name);

    }
    free(tab);
}

#endif