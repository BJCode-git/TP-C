#include "list.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct ll_node {
    void *value;
    struct ll_node *next;
} ll_node;

struct ll_list {
    struct ll_node *first;
    size_t size;
};

size_t ll_size(ll_list *list) {
    return list->size;
}

ll_list * ll_create(void) {
    ll_list * list = malloc(sizeof(ll_list));
    list->first = NULL;
    list->size = 0;
    return list;
}

void ll_append(ll_list *list, void *value) {
    ll_node * new_element = malloc(sizeof(ll_node));
    if(new_element == NULL) {
        fprintf(stderr, "Allocation error in ll_append\n");
        exit(1);
    }
    new_element->next = NULL;
    new_element->value = value;

    list->size++;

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

void ll_remove(ll_list *list, unsigned int value_idx)
{
    list->size--;
    if(value_idx == 0)
    {
        ll_node * fp = list->first;
        list->first = list->first->next;
        free(fp->value);
        free(fp);
        return;
    }
    ll_node *it = list->first->next;
    ll_node *pit = list->first;

    for(unsigned int i = 0; i < value_idx-1; i++) {
        pit = it;
        it = it->next;
    }
    ll_node * fp = it;
    pit->next = it->next;
    free(fp->value);
    free(fp);
}

void *ll_get(const ll_list *list, unsigned int value_idx) {

    ll_node *it = list->first;

    for(unsigned int i = 0; i < value_idx; i++) {
        it = it->next;
    }
    return it->value;
}

void ll_pop_first(ll_list *list){
    ll_node * second = list->first->next;
    free(list->first);
    list->first = second;
    list->size--;
}


void ll_free(ll_list *list) {
    if(list == NULL) return;

    while(list->size) {
        ll_pop_first(list);
    }
    free(list);
}


// ---- iterator functions -----


struct ll_iter {
    ll_node * cur_node;
    ll_node ** prev_node_next;

    ll_list * list;
};

ll_iter *ll_start(ll_list *list)
{
    if(list->first == NULL) 
    {
        return NULL;
    }

    ll_iter *it = malloc(sizeof(*it));
    it->prev_node_next = &list->first;
    it->cur_node = list->first;
    it->list = list;
    return it;
}

ll_iter *ll_iter_next(ll_iter *iter)
{
    if(iter->cur_node == NULL) // iterator invalidated by remove, we should just recover the next node
    {
        if(iter->prev_node_next == NULL) 
        {
            free(iter);
            return NULL;
        }
        iter->cur_node = *(iter->prev_node_next);
        return iter;
    }

    ll_node *next = iter->cur_node->next;

    if(next == NULL) {
        free(iter);
        return NULL;
    }
    iter->prev_node_next = &iter->cur_node->next;
    iter->cur_node = next;
    return iter;
}

void *ll_iter_value(ll_iter * iter)
{
    if(iter == NULL) return NULL;
    return iter->cur_node->value;
}

void ll_iter_remove(ll_iter * iter)
{
    iter->list->size--;
    ll_node *next = iter->cur_node->next;
    free(iter->cur_node->value);
    free(iter->cur_node);

    *(iter->prev_node_next) = next;

    if(next == NULL) {
        iter->prev_node_next = NULL;
        iter->cur_node = NULL;
        return;
    }

    // A trick to show that the iterator is invalid, but we remember what is the next node
    iter->cur_node = NULL;
}

// -------- Nouvelles fonctions à implémenter --------------

void *ll_find(ll_list *list, int (*match)(void*)) {
    
    ll_node *it = list->first;
    while(it != NULL) {
        if(match(it->value)) {
            return it->value;
        }
        it = it->next;
    }
    return NULL;
}


void *ll_forEach(ll_list *list, int (*f)(void*)) {
    
    ll_node *it = list->first;
    while(it != NULL) {
        f(it->value);
        it = it->next;
    }
    return NULL;
}
void *ll_filter(ll_list *list, int (*match)(void*, void*), void*data) {
    
    ll_list *new_list = ll_create();
    ll_node *it = list->first;
    while(it != NULL) {
        if(match(it->value, data)){
            ll_append(new_list, it->value);
        }
        it = it->next;
    }
    return new_list;
}

int ll_match_positive_int(void *el) {
    return *(int*)el > 0;
}


void *ll_find_data(ll_list *list, int (*match)(void*,void*), void *data){
    ll_node *it = list->first;
    while(it != NULL) {
        if(match(it->value, data)) {
            return it->value;
        }
        it = it->next;
    }
    return NULL;
}

int ll_match_int_equals(void *el, void *data){
    return *(int*)el == *(int*)data;
}
