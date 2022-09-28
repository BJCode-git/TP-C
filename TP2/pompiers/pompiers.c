#include <stdio.h>
#include <stdlib.h>

#define max(a,b) (a>b?a:b)
#define min(a,b) (a<b?a:b)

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

typedef struct Point{
    int x;
    int y;
}Point;

void print(rectangle *a, rectangle* b){
    printf("(%i,%i,%i,%i)  ;  ",a->position_x,a->position_y,a->largeur,a->hauteur);
    printf("(%i,%i,%i,%i) \n",b->position_x,b->position_y,b->largeur,b->hauteur);
}


/*
mindroit=min(x1+largeur1,x2+largeur2)
maxbas=max(y1,y2)
minhaut=min(y1+hauteur1,y2+hauteur2)
*/


bool intersection(rectangle* a, rectangle* b){

    if(a->hauteur==0 || a->largeur==0 || b->largeur==0 || b->hauteur==0)
        return false;

    int maxgauche=max(a->position_x,b->position_x),
        mindroit = min(a->position_x+a->largeur,b->position_x+b->largeur),
        maxbas = max(a->position_y,b->position_y),
        minhaut = min(a->position_y+a->hauteur,b->position_y+b->hauteur);


    if(maxgauche<mindroit && maxbas < minhaut)
        return true;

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
        scanf("%d",&(zones[i].position_x));
        scanf("%d",&(zones[i].position_y));
        scanf("%d",&(zones[i].largeur));
        scanf("%d",&(zones[i].hauteur));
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
