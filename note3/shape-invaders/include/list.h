
#ifndef LIST_HEADER_GUARD
#define LIST_HEADER_GUARD
#include <stdlib.h>
/**
 * @defgroup List List Module
 * @{
 *
*/

#define foreach(id, l) \
    for(\
        ll_iter * id ## __it_ = ll_start(l); \
        id = ll_iter_value(id ## __it_), id ## __it_ == NULL ? 0 : \
        (id = ll_iter_value(id ## __it_), 1); \
        id ## __it_ = ll_iter_next(id ## __it_) \
    )



struct ll_list;
typedef struct ll_list ll_list;

struct ll_iter;
typedef struct ll_iter ll_iter;

/**
 * create a node with the given value
 * 
 */
ll_list * ll_create(void);

/**
 * return the size
 * 
 */
size_t ll_size(ll_list *list);

/**
 * @brief remove the element at the given index
 * 
 * @param list 
 * @param value_idx 
 */
void ll_remove(ll_list *list, unsigned int value_idx);
/** 
 * append an element to the list with the 
 * given value
 */
void ll_append(ll_list *list, void *value);

/** 
 * remove the first element of the list.
 * The behavior is undefined if the list is empty
 */
void ll_pop_first(ll_list *list);


/** 
 * return the value at index i from the list. 
 * The behavior is undefined if there are less
 * than i+1 elements in the list.
 */
void * ll_get(const ll_list *list, unsigned int i);



/** 
 * free the list
 */
void ll_free(ll_list *list);

/**
 * @brief returns an iterator to the start of the list
 * 
 * @param list 
 * @return ll_iter* 
 */
ll_iter *ll_start(ll_list *list);

/**
 * @brief returns an iterator to the next element in the list. Returns NULL if there is no element next
 * 
 * @param iter 
 * @return ll_iter* 
 */
ll_iter *ll_iter_next(ll_iter *iter);

/**
 * @brief return the value at the current iterator, returns NULL if iterator is out of bounds
 * 
 * @return void* 
 */
void *ll_iter_value(ll_iter * iter);

/**
 * @brief remove and free the element at the current iterator
 * the given iterator is invalidated and you must call ll_iter_next to move to the next position.
 */
void ll_iter_remove(ll_iter * iter);




void *ll_find(ll_list *list, int (*match)(void*));

void *ll_find_data(ll_list *list, int (*match)(void*,void*), void *data);

/**@}*/

#endif