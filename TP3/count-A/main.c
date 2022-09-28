#include <stdio.h>


int main(void){

    int occurence=0;
    char string[1001];

    fgets(string,1001,stdin);

    int j =0;
    while(string[j]!='\0'){
        if(string[j]=='A')
            occurence++;
        j++;
    }

    printf("%i",occurence);

    return 0;
}