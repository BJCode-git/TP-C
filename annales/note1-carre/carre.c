#include <stdio.h>
#include <stdlib.h>

typedef unsigned long int ul;

int main(void){

    ul n=0,k=0;
    scanf("%lu", &n);

    while((k*k+1)<n){
        k++;
    }
    k = k*k+1;
    if(n==k)
        printf("PARFAIT");
    else
        printf("%lu",k);


    return 0;
}