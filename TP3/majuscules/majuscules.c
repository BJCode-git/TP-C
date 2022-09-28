#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv){
    if(argc > 1){

        char **chaines = (char **) malloc((argc-1)*sizeof(char*));


        for(int i=1; i<argc;i++){
            //printf("%s",argv[i]);

            chaines[i-1] = (char *) malloc((strlen(argv[i])+1)*sizeof(char));

            for(int j=0; j<strlen(argv[i]);j++){

                chaines[i-1][j]= argv[i][j];
                if('A'<=chaines[i-1][j] && chaines[i-1][j]<'Z')
                    chaines[i-1][j]+='a'-'A';

            }
            //chaines[i][strlen(argv[i])]='\0';
        }

        for(int i=0; i<argc-1;i++){
            printf("%s ",chaines[i]);
        }
    }

    return 0;
}