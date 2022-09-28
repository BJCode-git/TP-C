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

bool appartient(int x, int y,rectangle *r){
    if( r->position_x <= x && x < (r->position_x + r->largeur) &&
        r->position_y <= y && y < (r->position_y + r->hauteur)
        )
        return true;
    return false;
}

bool intersection(rectangle* a, rectangle* b){

    if( appartient(b->position_x, b->position_y,a)==true
        ||
        appartient(b->position_x+b->largeur, b->position_y, a)==true
        ||
        appartient(b->position_x, b->position_y+b->hauteur, a)==true
        ||
        appartient(b->position_x+b->largeur, b->position_y+b->hauteur, a)==true
    )
        return true;
    
    else if(appartient(a->position_x, a->position_y,b)==true
        ||
        appartient(a->position_x+a->largeur, b->position_y, b)==true
        ||
        appartient(a->position_x, a->position_y+a->hauteur, b)==true
        ||
        appartient(a->position_x+a->largeur, a->position_y+a->hauteur, b)==true)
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
