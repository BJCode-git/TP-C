#include <stdio.h>

int main(void){

    long unsigned int n = 0;

    scanf("%lu", &n);

    printf("%lu",(n+1)*n/2);

    return 0;
}