#include <stdio.h>


int main(void){

    int n = 0;
    scanf("%i",&n);
    

    if(n<1){
        printf("IMPOSSIBLE");
    }

    n++;

    for(int i=1;i<n;i++){
        for(int j=0;j<n-i-1;j++)
            putchar(' ');
        for(int j=n-1-i;j<n;j++)
            putchar('#');
        putchar('\n');
    }
    

    return 0;
}