#include <stdio.h>


int main(void){

    unsigned int prix[10]= {9, 5, 12, 15, 7, 42, 13, 10, 1, 20};
    unsigned int total = 0;
    unsigned int qte =0;

    for(unsigned char i=0;i<10;i++){
        scanf("%u",&qte);
        total+=qte*prix[i];
    }

    printf("%u",total);

    return 0;
}