#include <kirby.h>

void demi_tour_sur_place(){
    turnLeft(); 
    turnLeft();
}

void retour_arriere(){
    //demi-tour sur place
    demi_tour_sur_place();
    move();
    demi_tour_sur_place();
    //retour à l'orientation initiale
}

int main(void){

    createWorld();
    setSpeed(50);

    cleanWorld();
    return 0;
}