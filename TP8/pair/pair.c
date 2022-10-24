#include "pair.h"

/*typedef struct pair_t
{
  void *first;
  void *second;
} pair_t;*/


/**
  create a pair of elements
*/
pair_t *pair_create(void *first, void *second){
    pair_t *p = malloc(sizeof(pair_t));
    if(p==NULL)
        return NULL;
    p->first = NULL;
    p->second = NULL;
    return p;
}

/**
  get the first element of the pair
*/
void *pair_get_first(pair_t *pair){
    if(pair==NULL)
        return NULL;
    return pair->first;
}

/**
  get the first element of the pair
*/
void *pair_get_second(pair_t *pair){
    if(pair==NULL)
        return NULL;
    return pair->second;
}

/**
  free the pair but not the element
*/
void pair_free(pair_t *pair){
    if(pair!=NULL){
        free(pair->first);
        free(pair->second);
    }
}

/**
  swap the first and the second elements
*/
void pair_swap(pair_t *pair){
    if(pair==NULL)
        return;

    void* temp=pair->first;
    pair->first = pair ->second;
    pair->second = temp;

}