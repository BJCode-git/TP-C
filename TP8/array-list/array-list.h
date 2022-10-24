#ifndef AL
#define AL
#include <stdlib.h>
#include "tps_unit_test.h"

typedef struct 
llist{
    void** list;
    size_t allocated;
    size_t size;

}list_t;


list_t* list_create(void);
size_t list_size(list_t *l);
void list_free(list_t *l);
 
int list_append(list_t *l, void* n);
int list_prepend(list_t *l, void* n);
int list_insert(list_t *l,size_t idx, void* n);
 
void* list_get(list_t *l,size_t idx);
void list_set(list_t *l,size_t idx,void* n);
void* list_take(list_t *l,size_t idx);
 


 



#endif