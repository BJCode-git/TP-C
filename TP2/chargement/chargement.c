#include <stdio.h>
#include <stdlib.h>

void progressBar(int n){
    char bar[13];
    bar[0] = '[';
    bar[11] = ']';
    bar[12] = '\0';

    if(n<0)
        n=0;
    else if(n>10)
        n=10;

    for(unsigned char i = 1; i<n+1;i++){
        bar[i] = '=';
    }
    for(unsigned char i = n+1; i<11;i++){
        bar[i] = ' ';
    }
    
    printf("%s \n",bar);
}

int main(void){

    int n = 0;
    //printf("Entrez n : \n");
    scanf("%i",&n);
    progressBar(n);

    return 0;
}