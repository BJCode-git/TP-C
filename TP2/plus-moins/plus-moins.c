#include <stdio.h>

int main(void){
    int x = 0, y = 0,
        n_tentatives = 0;

    scanf("%i",&x);

    do{
        scanf("%i",&y);

        if(y < x)
            printf("c'est plus \n");
        else if(x <y )
            printf("c'est moins \n");

        n_tentatives++;
    }while( x != y);
    
    printf("Nombre d'essais nécessaires : \n%i \n",n_tentatives);
    return 0; 
}