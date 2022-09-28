#include <stdio.h>
#include <stdlib.h>


int main(void){

    int pas = 0;
    int *chemin =NULL;

    scanf("%i",&pas);
    chemin = (int *) malloc(pas*sizeof(int));
    if(chemin == NULL)
        return 1;
    

    for(unsigned int i = 0; i<pas;i++){
        scanf("%i",chemin+i);
    }

    for(int i = pas-1; i>=0;i--){
        switch(chemin[i]){
            case 1 :
                printf("2\n");
                break;
            
            case 2 :
                printf("1\n");
                break;

            case 3 :
                printf("3\n");
                break;

            case 4 :
                printf("5\n");
                break;

            case 5 :
                printf("4\n");
                break;

            default:
                continue;
        }
    }

    free(chemin);

    return 0;
}