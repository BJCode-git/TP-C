#include <kirby.h>

int main(void){

    // on récupère tous les fruits sur la première case
    while (isOnFruit())
    {
        getFruit();
    }

    //on vance et dépose un fruit tant qu'on en a
    while (!bagIsEmpty())
    {
        putFruit();
        move();
    }

    // on fait demi tour
    turnLeft();turnLeft();

    //on retourne à la première case
    while (frontIsClear())
    {
        move();
    }
    // on refait demi tour pour être dans l'orientation initiale
    turnLeft();turnLeft();
    
    return 0;
}