#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv){

    char **chaines = (char **) malloc(argc*sizeof(char*));

    for(int i=0; i<argc;i++){
        printf("%s",argv[i]);

        chaines[i] = (char *) malloc((strlen(argv[i])+1)*sizeof(char));

        for(int j=0; j<strlen(argv[i]);j++){

            chaines[i][j]= argv[i][j];
            if(96<chaines[i][j] && chaines[i][j]<123)
                chaines[i][j]-=26;

        }
        //chaines[i][strlen(argv[i])]='\0';
    }

    for(int i=0; i<argc;i++){
        printf("%s",chaines[i]);
    }

    return 0;
}