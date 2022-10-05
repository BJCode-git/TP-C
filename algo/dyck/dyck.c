#include <stdlib.h>
#include <stdio.h>


int main(int argc,char** argv){

    if(argc !=2){
        printf("Usage: dyck [word]\n");
        return 2;
    }

    unsigned int p_d =0, p_g =0;
    unsigned int i=0;

    while(argv[1][i]!='\0'){
        if(argv[1][i]=='(')
            p_g++;
        else if(argv[1][i]==')')
            p_d++;
        i++;
    }

    if(p_g!=p_d)
        return 1;


    return 0;
}