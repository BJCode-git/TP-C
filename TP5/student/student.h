#ifndef STUDENT
#define STUDENT
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char * name;
    int birthYear;
    int id;
} Student;

Student * student_create(void){

    FILE *f = fopen("log.txt","w");
    Student *s = malloc(sizeof(Student));
    fprintf(f,"Creating student ...\n");


    if(s==NULL)
        return NULL;
    fprintf(f,"\t Student mem allocated ...\n");

    s->name = NULL;
    s->name=(char* )malloc(100*sizeof(char));
    fprintf(f,"\t Name mem allocated ...\n");

    if( s->name == NULL){
        free(s);
        return NULL;
    }


    fgets(s->name,99,stdin);
    fprintf(f,"\t\t Name = %s \n",s->name);
    scanf("%i",&(s->birthYear));
    fprintf(f,"\t\t birthYear = %i \n",s->birthYear);
    scanf("%i",&(s->id));
    fprintf(f,"\t\t id = %i \n",s->id);

    fprintf(f,"Student created !\n");
    fclose(f);
    return s; 
}


void student_print(Student * s){
    if(s==NULL)
        return;
    printf("id:        %i\n",s->id);
    printf("name:      %s\n",s->name);
    printf("birthYear: %i\n",s->birthYear); 
}

void fstudent_print(Student * s){

    FILE *f = fopen("log.txt","a");
    if(s==NULL){
        fprintf(f,"Student null \n\n");
        fclose(f);
        return;
    }

    fprintf(f,"id:        %i\n",s->id);
    fprintf(f,"name:      %s\n",s->name);
    fprintf(f,"birthYear: %i\n\n",s->birthYear); 

    fclose(f);
}

void student_free(Student * s){
    
    if(s==NULL)
        return;

    fstudent_print(s);
    if(s->name != NULL)
        free(s->name);
    free(s);
}

#endif 