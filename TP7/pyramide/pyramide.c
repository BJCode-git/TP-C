#include <stdio.h>
#include <stdlib.h>
#define max(a,b) (a<b ? b :a)

typedef unsigned long long int ul;

int main(void){

    unsigned char n=0;
    unsigned int nb =0;
    ul *t = NULL, max=0;

    scanf("%uc",&n);
    t = (ul *) calloc(n*(n+1)/2,sizeof(ul));

    for(ul i=0;i<n-1;i++){
        for(ul j = 0;j<=i;j++){
            scanf("%u",&nb);
            t[j+i]+=nb;
            t[j+2*i+1] = max(t[2*i+1], t[j+i]);
            t[j+2*i+2] = max(t[2*i+2], t[j+i]);

        }
    }

    max = t[n-1];

    for(ul j=0;j<n;j++){
        scanf("%u",&nb);
        t[j+n-1]+=nb;
    }

    printf("%llu",t[n-1]);

    return 0;

}

/*

    ul tot=0,max =0;
    unsigned char n=0;
    unsigned int nb =0;

    scanf("%uc",&n);

    for(ul i=0;i<n;i++){
        max=0;
        for(ul j = 0;j<=i;j++){
            scanf("%u",&nb);
            max = max < nb ? nb : max;
        }
        tot+=max;
    }

    printf("%llu",tot);

*/