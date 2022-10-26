#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long long int ul;


int main(void){
    ul n=0;
    long double r=0, a=0;
    scanf("%llu", &n);
    r = sqrtl(n-1);
    a = floor(r);

    if (r-floor(r)==0){
        printf("PARFAIT");
    }
    else{
        //a++;
        printf("%llu",(ul)(a*(a+2)));
    }
    
    return 0;
}

/*
int main(void){

    ul n=0,k=0, r=0;
    scanf("%llu", &n);
    r = (ul) sqrt(n) -1;

    while(k<=r && (k*k+1)<n){
        k++;
    }
    if(n==k*k+1)
        printf("PARFAIT");
    else{
        while(k*k+1<n)
            k++;
        printf("%llu",k*k+1);
    }


    return 0;
}*/