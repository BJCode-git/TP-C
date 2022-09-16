#include <kirby.h>

int main(void){
    createWorld();

    u_char n = 0;

    while (isOnFruit())
    {
        getFruit();
        n++;
    }

    // se deplace a une autre case et pose les pommes 
    turnLeft();turnLeft();
    move();

    for(u_char i=0; i<n;i++){
        putFruit();
    }

    // retourne au centre et pose les bananes

    turnLeft();turnLeft();
    move();

    for(u_char i=0; i<n;i++){
        putFruit();
    }

    // on récupère les pommes
    turnLeft();turnLeft();
    move();

    while (isOnFruit())
    {
        getFruit();
    }

    // on retourne au centre 
    turnLeft();turnLeft();
    move();

    cleanWorld();
    return 0;
}