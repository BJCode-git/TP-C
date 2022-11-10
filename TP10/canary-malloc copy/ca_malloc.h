#ifndef CA_MALLOC_H
#define CA_MALLOC_H

#include <stdlib.h>
#include <stdio.h>

void *ca_malloc(int n);
void ca_free(void *ptr);
void print(size_t n, void *p);

#endif