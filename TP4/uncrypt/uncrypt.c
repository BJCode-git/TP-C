#include <stdlib.h>
#include <stdio.h>


int main(void)
{

    char clair[26];
    unsigned char msg[10000];
    unsigned char cle[] ="monsieur jack, vous dactylographiez bien mieux que votre ami wolf.";
    char buffer[10000];
    fgets(buffer,10000,stdin);

    for(unsigned char i=0;i<26;i++){
        clair[i]=0;
    }

    unsigned int index=0;
    while(buffer[index]!='.'){
        clair[buffer[index]-'a']=cle[index];
        index++;
    }
    index++;

    unsigned int i=0;
    while(buffer[index]!='\0'){
        if('a'<=buffer[index] && buffer[index]<='z')
            msg[i]=clair[buffer[index]-'a'];
        else
            msg[i]=buffer[index];
        i++;
        index++;
    }
    msg[i]=buffer[index];

    printf("%s%s",cle,msg);
    

    return 0;
}
