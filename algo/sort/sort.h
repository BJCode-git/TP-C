#ifndef SORT
#define SORT

void swap(int *t, int i, int j){
    if(i==j)
        return;

    int temp = t[i];
    t[i] = t[j];
    t[j] = temp;

}

/*

 0 si la valeur en `i` est égal à la valeur en `j`.
* < 0 si la valeur en `i` est inférieure à la valeur en `j`.
* > 0 si la valeur en `i` est supérieur à la valeur en `j`.

*/

int cmp(const int *t, int i, int j){

    return t[i] - t[j];
}

int partitionner(int  *t, int d, int f, int pivot){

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


void qsort(int *t,int d, int f){
    //pivot = dernier élément
    if(d>=f)
        return;

   int pivot = d;
    pivot = partitionner(t, d, f, pivot);
    qsort(t,d, pivot-1);
    qsort(t, pivot+1, f);

}


void sort(int *t, int l){

    qsort(t,0,l-1);
}

#endif