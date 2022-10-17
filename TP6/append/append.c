#include "append.h"
#include <string.h>
#include <stdlib.h>


int append(int ** tab, size_t *size, int value){
    int *t= (int *) realloc(tab,(*size+1)*sizeof(int));
    if(t==NULL){
        return 0;
    }
    else{
        tab[*size]=0;
        return 1;
    }

}