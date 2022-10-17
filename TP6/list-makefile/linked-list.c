#include "linked-list.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct ll_node {
    int value;
    struct ll_node *next;
} ll_node;

struct ll_list {
    struct ll_node *first;
};


ll_list * ll_create(void) {
    ll_list * list = malloc(sizeof(ll_list));
    if(list==NULL)
        return NULL;
    list->first = NULL;
    return list;
}

void ll_append(ll_list *list, int value) {
    ll_node * new_element = malloc(sizeof(ll_node));
    if(new_element == NULL) {
        fprintf(stderr, "Allocation error in ll_append\n");
        exit(1);
    }
    new_element->next = NULL;
    new_element->value = value;

    if(list->first == NULL) {
        list->first = new_element;
        return;
    }

    ll_node *it = list->first;
    while(it->next != NULL) {
        it = it->next;
    }
    it->next = new_element;
}

int ll_get(const ll_list *list, unsigned int value_idx) {

    ll_node *it = list->first;

    for(unsigned int i = 0; i < value_idx; i++) {
        it = it->next;
    }
    return it->value;
}

void free_node(ll_node *n){
    if(n!=NULL && n->next!=NULL){
        free_node(n->next);
    }
    free(n);
}
/*
void ll_free(ll_list *list) {
    if(list==NULL)
        return;
    
    free_node(list->first);
    free(list);
    
}*/

void ll_free(ll_list *list) {
    if(list == NULL) {
        return;
    }
    ll_node *it = list->first;
    ll_node *it2 = list->first;

    while(it->next != NULL && it2 != NULL){
        it2=it->next;
        free(it);
        it=it2;
    }
    free(list);
}



size_t ll_size(ll_list *l){
    if(l==NULL)
        return 0; 
    ll_node *n= l->first;
    size_t s=0;
    while (n!=NULL)
    {
        n = n->next;
        s++;
    }
    return s;
}

void ll_prepend(ll_list *list, int value){
    if(list==NULL)
        return;

    ll_node *n = (ll_node*) malloc(sizeof(ll_node));
    n->value = value;
    n->next = list->first;
    
    list->first = n;

}


int ll_first(ll_list *l){
    if(l==NULL)
        return -1;
    else if( l->first ==NULL)
        return -1;
    else return l->first->value;
}

int ll_last(ll_list *l){
    if(l==NULL)
        return -1;
    else if( l->first ==NULL)
        return -1;
    else{
        ll_node *n= l->first;
        int v=n->value;
        while (n!=NULL)
        {
            v=n->value;
            n = n->next;
            
        }
        return v;
    }
}

void ll_pop_last(ll_list *l){
    if(l==NULL)
        return ;
    else if( l->first == NULL)
        return;
    else if(l->first->next == NULL){
        free(l->first);
        l->first = NULL;
    }

    else{
        ll_node *n= l->first;
        ll_node *previous= l->first;
        while (n->next!=NULL)
        {
            previous = n;
            n=n->next;
            
        }
        free(n);
        previous->next =NULL;
    }
}

void ll_pop_first(ll_list *l){
    if(l==NULL)
        return ;
    else if( l->first == NULL)
        return;
    else{
        ll_node *n= l->first->next;
        free(l->first);
        l->first = n;
    }
}
