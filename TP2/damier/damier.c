#include <stdio.h>

int main(void){

    unsigned int n = 0;
    scanf("%u",&n);
    char c ='#';
    char pair = n%2;

    for(unsigned int i = 0; i<n; i++){

        for(unsigned int j=0; j<n; j++){
            putchar(c);
            if(c =='#')
                c='.';
            else
                c='#';
        }
        //if(i=!n-1)
            putchar('\n');
            //printf("\n c vaut : %c \n",c);
        
        if(c =='#' && !pair)
            c='.';
        else if(!pair)
            c='#';

    }

    return 0;

}