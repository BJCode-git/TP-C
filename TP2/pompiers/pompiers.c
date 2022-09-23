#include <stdio.h>
#include <stdlib.h>

typedef enum bool{
    false = 0,
    true = 1
}bool;

typedef struct rectangle{
    int hauteur;
    int largeur;
    int position_x;
    int position_y;
}rectangle;

void print(rectangle *a, rectangle* b){
    printf("(%i,%i,%i,%i)  ;  ",a->position_x,a->position_y,a->largeur,a->hauteur);
    printf("(%i,%i,%i,%i) \n",b->position_x,b->position_y,b->largeur,b->hauteur);
}

bool est_compris(int position, int borne_inf, int borne_sup){
    if( borne_inf <= position && position < borne_sup)
        return true;
    return false;
}

bool intersection(rectangle* a, rectangle* b){

    if( est_compris(b->position_x, a->position_x, a->position_x + a->largeur)==true
        &&
        est_compris(b->position_y, a->position_y, a->position_y + a->hauteur)==true
    )
        return true;


    else if( est_compris(a->position_x, b->position_x, b->position_x +b->largeur)==true
        &&
        est_compris(a->position_y, b->position_y, b->position_y +b->hauteur)==true)
        return true;

    else
        return false;

}

int main(void){

    unsigned int n = 0;
    scanf("%u", &n);
    n=2*n;
    rectangle *zones;
    zones = (rectangle*) malloc(n*sizeof(rectangle));
    //printf("Entrées à lire ");
    for(unsigned int i=0; i<n; i++){
        scanf("%i",&(zones[i].position_x));
        scanf("%i",&(zones[i].position_y));
        scanf("%i",&(zones[i].largeur));
        scanf("%i",&(zones[i].hauteur));
    }

    for(unsigned int i = 0;i<n-1;i+=2){
        //print(&zones[i],&zones[i+1]);
        if(intersection(&zones[i],&zones[i+1])==true)
            printf("OUI\n");
        else
            printf("NON\n");
    }

    free(zones);
    return 0;
}
