#include <stdio.h>

int main(void){
    unsigned int positionDepart = 0,
                 largeurEmplacement = 0,
                 nbVendeurs = 0;

    scanf("%u",&positionDepart);
    scanf("%u",&largeurEmplacement);
    scanf("%u",&nbVendeurs);

    for(unsigned int i = 0; i<nbVendeurs+1; i++){
        printf("%u\n",positionDepart + i*largeurEmplacement);
    }

    return 0;
    
}