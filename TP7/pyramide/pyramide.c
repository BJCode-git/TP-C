#include <stdio.h>
#include <stdlib.h>
#define max(a,b) (a<b ? b :a)

typedef unsigned long long int ul;

void print(ul *t, size_t n){
    printf("size : %lu",n);
    for(unsigned char i=0;i<n-1;i++){
        for(unsigned char j = 0;j<=i;j++){
            int index1 = i*(i+1)/2 +j;
            printf("%llu | ",t[index1]);
        }
        printf("\n");
    }

}

int main(void){

    unsigned char n=0;
    unsigned int nb =0;
    ul *t = NULL, max=0;

    int qqc=0;
    scanf("%i",&qqc);
    n=(unsigned char) qqc;
    t = (ul *) calloc(n*(n+1)/2,sizeof(ul));

    for(unsigned char i=0;i<n-1;i++){
        for(unsigned char j = 0;j<=i;j++){
            scanf("%u",&nb);
            int index1 = i*(i+1)/2 +j,index2 = (i+1)*(i+2)/2 +j;
            t[index1]+=nb;

            t[index2] = max(t[index2], t[index1]);
            t[index2+ 1] = max(t[index2+1], t[index1]);

            if(j!=0)
                t[index2-1] =  max(t[index2-1], t[index1]);
        }
        //print(t,n);
    }

    int index=n*(n-1)/2;
    max = t[index];
    
    for(unsigned char j=0;j<n;j++){
        scanf("%u",&nb);
        t[index+j]+=nb;
        if(max<t[index+j])
            max = t[index+j];
    }

    printf("%llu\n",max);

    free(t);
    return 0;

}
