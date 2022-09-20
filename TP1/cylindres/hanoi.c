#include "hanoi.h"


typedef unsigned char uchar;

void hanoi(uchar n, uchar d, uchar a, uchar i){
    if(n!=0){
        hanoi(n-1,d,i,a);
        deplacer(d,a);
        hanoi(n-1,i,a,d);
    }
    return;
}

int main(void){
    hanoi(4,1,3,2);
    return 0;
}