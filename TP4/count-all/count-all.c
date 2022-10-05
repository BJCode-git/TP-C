#include <stdlib.h>
#include <stdio.h>


int main(int argc, char **argv){

    if(argc!=2)
        return 42;
    
    unsigned int i =0;
    unsigned char t[26];
    for(unsigned char j=0;j<26;j++){
        t[j]=0;
    }
    
    while(argv[1][i]!='\0'){
        if( 64<argv[1][i] && argv[1][i]<91) 
            t[argv[1][i]-65]++;
        else if(96<argv[1][i] && argv[1][i]<123)
            t[argv[1][i]-97]++;
        i++;
    }

    for(unsigned char j=0;j<26;j++)
        printf("%c:%u\n",(j+97),t[j]);

    return 0;
}