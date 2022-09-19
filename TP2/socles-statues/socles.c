#include <stdio.h>


int main(void){
    unsigned int base, sup, volume=0;

    scanf("%u",&base);
    scanf("%u",&sup);

    for(unsigned int i= base; i>=sup ; i--){
        volume += i*i;
    }
    printf("%u",volume);

    return 0;
}