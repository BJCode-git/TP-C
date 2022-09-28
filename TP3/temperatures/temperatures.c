#include <stdio.h>
#include <stdlib.h>

int main(void){

    unsigned int n =0;
    int max= 0, min =0;
    int *mesures = NULL;

    scanf("%u",&n);
    scanf("%i",&min);
    scanf("%i",&max);

    mesures = (int*) malloc(n*sizeof(int));

    for(unsigned int i =0;i<n;i++){
        //mesures[i]=0;
        scanf("%i",&mesures[i]);
    }

    for(unsigned int i =0;i<n;i++){
        if(mesures[i]<min || mesures[i]>max){
            printf("Alerte !!");
            break;
        }
        printf("Rien à signaler\n");
    }

    free(mesures);

    return 0;
}