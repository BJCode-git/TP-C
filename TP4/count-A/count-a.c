#include <stdlib.h>
#include <stdio.h>


int main(int argc, char **argv){
    unsigned int count=0;

    if(argc!=2)
        return 42;

    unsigned int i =0;

    while(argv[1][i]!='\0'){
        if(argv[1][i]=='A')
            count++;
        i++;
    }

    printf("%i",count);
    return 0;
}