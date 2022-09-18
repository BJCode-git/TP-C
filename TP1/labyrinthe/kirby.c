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

void turnRight(){
    turnLeft();turnLeft();
    turnLeft();
}

int main(void){

    createWorld();
    setSpeed(50);


    demi_tour_sur_place();
    move();move();move();

    turnLeft();
    move(); move();

    turnRight();
    move(); 

    turnLeft();
    move(); move();

    turnLeft();
    move(); move();


    turnLeft();
    move(); 

    turnRight();
    move(); move();

    turnLeft(); move();

    getFruit();


    cleanWorld();
    return 0;
}