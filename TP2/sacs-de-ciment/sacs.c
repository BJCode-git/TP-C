#include <stdio.h>

int main(void){

    float d = 0.0;
    int n =0;
    scanf("%f",&d);

    while(d>0){
        d-=60;
        n++;
    }
    printf("%d", n*45);
    return 0;
}