#include <stdio.h>
#include <stdlib.h>
#define max(a,b) (a<b ? b :a)

typedef unsigned long long int ul;

void print(ul *t, size_t n){
    printf("size : %lu",n);
    for(unsigned int  i=0;i<n-1;i++){
        for(unsigned int  j = 0;j<=i;j++){
            int index1 = i*(i+1)/2 +j;
            printf("%llu | ",t[index1]);
        }
        printf("\n");
    }

}

void printm(ul **t, size_t n){

     for(unsigned int  i=0;i<n;i++){
        for(unsigned int  j = 0;j<=i;j++){
            printf("%llu | ",t[i][j]);
        }
        printf("\n");
    }

}

int aux1(void);

ul chemin(matrice,ifin,jdeb,jfin){
    if(jdeb==jfin)
        return matrice[0][0];
    
    ul cg = chemin(matrice,ifin-1,jdeb,jfin-1);
    ul cd = chemin(matrice,ifin-1,jdeb,jfin-1);
    
}



int main(void){

    aux1();
    return 0;

}

int aux2(void){

    unsigned int  n=0;
    unsigned int nb =0;
    ul **t = NULL, max=0;

    scanf("%u",&n);
    t = calloc(n,sizeof(ul*));
    for(unsigned int i=0;i<n;i++){
        t[i] = calloc(n,sizeof(ul));
    }

    for(unsigned int i =0; i<n-1;i++){
        for(unsigned j = 0; j<=i;j++){

            scanf("%u",&nb);
            t[i][j]+=nb;
            t[i+1][j] = max(t[i+1][j],t[i][j]);
            t[i+1][j+1] = max(t[i+1][j+1],t[i][j]);

            if(j!=0){
                t[i+1][j-1] = max(t[i+1][j-1],t[i][j]);
            }
        }
    }

    max = t[n-1][0];
    
    for(unsigned int  j=0;j<n;j++){
        scanf("%u",&nb);
        t[n-1][j]+=nb;
        if(max<t[n-1][j])
            max = t[n-1][j];
    }

    printf("%llu\n",max);

    for(unsigned int i=0;i<n;i++){
        free(t[i]);
    }
    free(t);
    return 0;

}

int aux1(void){

    unsigned int  n=0;
    unsigned int nb =0;
    ul *t = NULL, max=0;

    scanf("%u",&n);
    t = (ul *) calloc(n*(n+1)/2,sizeof(ul));

    for(unsigned int  i=0;i<n-1;i++){
        for(unsigned int  j = 0;j<=i;j++){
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
    
    for(unsigned int  j=0;j<n;j++){
        scanf("%u",&nb);
        t[index+j]+=nb;
        if(max<t[index+j])
            max = t[index+j];
    }

    printf("%llu\n",max);

    free(t);
    return 0;

}
