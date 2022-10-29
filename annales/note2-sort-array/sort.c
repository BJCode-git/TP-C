#include "sort.h"

int cmp(const void * first, const void * second ) {
    int firstDouble = * (const double *) first;
    int secondDouble = * (const double *) second;
    return (int) (firstDouble - secondDouble);
}

void swap(double *t, int i, int j){
    if(i==j)
        return;

    double temp = t[i];
    t[i] = t[j];
    t[j] = temp;

}

int partitionner(double  *t, int d, int f, int pivot){

    swap(t,pivot,f);
    int j = d;
    for(int i=d;i<f;i++){
        if(t[i]<t[f]){
            swap(t,i,j);
            j++;
        }
    }
    swap(t,f,j);

    return j;
}


void Myqsort(double *t,int d, int f){
    //pivot = dernier élément
    if(d>=f)
        return;

   int pivot = d;
    pivot = partitionner(t, d, f, pivot);
    Myqsort(t,d, pivot-1);
    Myqsort(t, pivot+1, f);

}


void Mysort(double *t, int l){

    Myqsort(t,0,l-1);
}
