#include "parser.h"
#include <stdlib.h>
#include <stdio.h>


int parse(const char * line, double *a, double *b, char *op){
    FILE *f = fopen("log.txt","w");

    if( line == NULL || a==NULL || b == NULL || op==NULL){
        fclose(f);
        return PARSE_ERROR_FORMAT;
    }
    fprintf(f,"%s\n",line);

    char *end;
    
    *a =  strtod( line,&end); 

    if( *a== 0L && end == line){
        fprintf(f,"*a== 0L || *end == line\n");
        fclose(f);
         
        return PARSE_ERROR_FORMAT;
    }
    fprintf(f,"a lu : %lf\n", *a);

    if(*end!='\0')
        end++;
    else 
        return PARSE_ERROR_FORMAT;

    *op=*end;
    end++;
    fprintf(f,"Operateur : %c \n", *op);
    char *next = end;

    *b =  strtod( next,&end); 

    if( *b== 0L || end == line){
        fprintf(f,"*b== 0L || *end == line\n");
        fclose(f);
         
        return PARSE_ERROR_FORMAT;
    }
    fprintf(f,"b lu : %lf\n", *b);

      
    
    switch (*op)
    {
        case'\0':
            fprintf(f,"return PARSE_ERROR_FORMAT\n");
            fclose(f);
            return PARSE_ERROR_FORMAT;
        
        case '+':
            fprintf(f,"return PARSE_OK\n");
            fclose(f);
            return PARSE_OK;
        case '-':
           fprintf(f,"return PARSE_OK\n");
            fclose(f);
            return PARSE_OK;
        case '/':
             
           fprintf(f,"return PARSE_OK\n");
            fclose(f);
             
            return PARSE_OK;
        case '*':
              
            fprintf(f,"return PARSE_OK\n");
            fclose(f);
             
            return PARSE_OK;
        case '^':
              
            fprintf(f,"return PARSE_OK\n");
            fclose(f);
             
            return PARSE_OK;
        default:
            fprintf(f,"return PARSE_ERROR_OPERATION\n");
            fclose(f);
             
            return PARSE_ERROR_OPERATION;
    }
    
}