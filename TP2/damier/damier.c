#include <stdio.h>

int main(void){

    unsigned int n = 0;
    scanf("%u",&n);
    char c ='#';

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
        if(c =='#')
            c='.';
        else
            c='#';

    }

    return 0;

}