#include <stdlib.h>
#include <stdio.h>
#include <string.h>


void removeLetter(char *s, char c){
    if(c=='\0')
        return;

    unsigned char shift=0;
    unsigned int i=0, n=strlen(s);
    //printf("Entrée : %s , %c \n",s,c);

    while(i+shift<=n){
        if(s[i]==c){
            shift++;
        }
        if(s[i+shift]!=c)
            s[i]=s[i+shift];
        else
            continue;
        //printf("\t %c <- %c\n",s[i],s[i+shift]);
        i++;
    }

    //printf("Sortie : %s\n",s);

}