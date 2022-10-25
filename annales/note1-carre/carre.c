#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long int ul;

int main(void){

    ul n=0,k=0, r=0;
    scanf("%lu", &n);
    r = (ul) sqrt(n) -1;

    while(k<=r && (k*k+1)<n){
        k++;
    }
    k = k*k+1;
    if(n==k)
        printf("PARFAIT");
    else
        printf("%lu",k);


    return 0;
}