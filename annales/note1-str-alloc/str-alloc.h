#ifndef STRA
#define STRA
#include <stdlib.h>
#include <stdio.h>


typedef struct
{
    char* first_name,*last_name;
} student_t;


void strAlloc(student_t *s, unsigned long long n){
    if(s==NULL)
        return;
    s->first_name =(char * ) calloc(n,sizeof(char));
    s->last_name = NULL;
    if(s->first_name==NULL)
        return;
    
    s->last_name =(char * ) calloc(n,sizeof(char));
    if(s->last_name==NULL){
        free(s->first_name);
        s->first_name = NULL;
    }
}

#endif