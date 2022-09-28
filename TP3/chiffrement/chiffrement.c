#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main(void){

    int hash_table[26] = {'y','h','e','s','o','c','v','x','d','u','i','g','l','b','k','r','z','t','n','w','j','p','f','m','a','q'};

    char *buffer = NULL, *string = NULL;
    buffer = (char *) malloc(500*sizeof(char));

    fgets(buffer,500, stdin);

    string = (char *) malloc((strlen(buffer)+1)*sizeof(char));

    strcpy(string,buffer);
    free(buffer);

    for(int i=0; i<=strlen(string);i++){
        if(string[i]>='a' && string[i]<='z'){
            string[i]= hash_table[string[i]-'a'];
        }
    }

    printf("%s",string);

    free(string);

    return 0;
}