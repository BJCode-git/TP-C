#include "array-list.h"

list_t* list_create(void){
    list_t *t = NULL;
    t=malloc(sizeof(list_t));
    if(t==NULL)
        return NULL;

    t->list=NULL;
    t->list = malloc(5*sizeof(void*));
   
    t->size = 0;
    t->allocated = 5;
    if(t->list == NULL){
        t->allocated = 0;
        free(t);
        return NULL;
    }
    return t;
}

size_t list_size(list_t *l){
    
    return l->size;
    //return 0;
} 

void list_free(list_t *l){
    if(l==NULL)
        return;
    /*
    for(size_t i=0; i<l->allocated;i++){
        free(l->list[i]);
    }*/
    free(l->list);
    free(l);
}
 
int list_append(list_t *l, void* n){
    if(l==NULL)
        return 0;

    if(l->size+1>=l->allocated){
        void **p=l->list;
        p = realloc(l->list,2*(l->size+1)*sizeof(void*));
        if(p==NULL)
            return 0;
        l->list = p;
        l->allocated = 2*(l->size+1);
    }

    l->list[l->size] = n;
    l->size++;

    return 1;    
}

int list_prepend(list_t *l, void* n){
    if(l==NULL)
        return 0;

    if(l->size+1>l->allocated){
        void **p=NULL;
        p = realloc(l->list,2*(l->size+1)*sizeof(void*));
        if(p==NULL)
            return 0;
        l->list = p;
        //free(l->list);
        l->allocated=2*(l->size+1);
        
    }

    for(int i=l->size; i>0;i--){
        l->list[i]=l->list[i-1];
    }

    l->list[0]=n;
    l->size++;
    

    return 1;
}

int list_insert(list_t *l,size_t idx, void* n){
    if(l==NULL)
        return 0;

    if(l->size+1>l->allocated){
        void **p;
        p = realloc(l->list,2*(l->size+1)*sizeof(void*));
        if(p==NULL)
            return 0;
        //free(l->list);
        l->list = p;
        l->allocated=2*(l->size+1);
    }

    l->list[l->size]=n;
    void* temp;
    for(int i=l->size; i>idx;i--){
        temp = l->list[i-1];
        l->list[i-1]=l->list[i];
        l->list[i] = temp;
    }

    
    l->size++;

    return 1;
}
 
void* list_get(list_t *l,size_t idx){
    if(idx<l->size)
        return l->list[idx];
    return l->list[l->size-1];
}

void list_set(list_t *l,size_t idx,void* n){
    if(idx<l->size)
        l->list[idx]=n;

}

void* list_take(list_t *l,size_t idx){
    
    if(l==NULL)
        return NULL;
    
    void *e=l->list[idx];
    void *temp;
    for(size_t i=idx; i<l->size-1;i++){
        temp = l->list[i];
        l->list[i]=l->list[i+1];
        l->list[i+1]=temp;
    }
    l->size--;
    //free(l->list[l->size]);
    
    return e;

}