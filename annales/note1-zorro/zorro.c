#include <stdio.h>

int main(void){

    int n=0;
    scanf("%i",&n);

    if(n>1){
        
        for(int i=0;i<n;i++){
            printf("_");
        }
        printf("\n");
        
        //diagonale
        for(int i=0;i<n-1;i++){
            for(int j=0;j<n-1-i;j++)
                printf(" ");
            printf("/\n");
        }


        printf("/");
        for(int i=1;i<n;i++){
            printf("_");
        }
    }
    else
        printf("IMPOSSIBLE");


    return 0;
}