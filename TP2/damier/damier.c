#include <stdio.h>

int main(void){

    int n = 0;
    scanf("%i",&n);
    char c ='#';

    for(int i = 0; i<n; i++){

        for(int j=0; j<n; j++){
            putchar(c);
            if(c =='#')
                c='.';
            else
                c='#';
        }
        putchar('\n');
        if(c =='#')
                c='.';
            else
                c='#';

    }

    return 0;

}