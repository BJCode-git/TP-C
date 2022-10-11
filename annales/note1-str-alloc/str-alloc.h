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
    s->first_name =(char * ) malloc((n+1)*sizeof(char));
    if(s->first_name==NULL)
        return;
    
    s->last_name =(char * ) malloc((n+1)*sizeof(char));
    if(s->last_name==NULL)
        free(s->first_name);
}

#endif