#include <stdio.h>
#include <stdlib.h>

int main(void){

    typedef unsigned long long int ul;

    ul tot=0,max =0, n=0, nb=0;
    scanf("%llu",&n);

    for(ul i=0;i<n;i++){
        max=0;
        for(ul j = 0;j<=i;j++){
            scanf("%llu",&nb);
            max = max < nb ? nb : max;
        }
        tot+=max;
    }

    printf("%llu",tot);

}