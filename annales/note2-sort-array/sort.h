#ifndef SORT_H
#define SORT_H

int cmp(const void * first, const void * second );
int partitionner(double  *t, int d, int f, int pivot);
void Myqsort(double *t,int d, int f);
void Mysort(double *t, int l);
void swap(double *t, int i, int j);

#endif