
#ifndef PERMUT
#define PERMUT

void permut(int *a, int *b, int *c){
    int temp = *a;
    *a = *b;
    *b = *c;
    *c = temp;
}

#endif