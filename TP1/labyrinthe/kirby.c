#include <kirby.h>

int main (void){
    createWorld();

    while (!isOnFruit() && frontIsClear()) 
    {
        move();
    }

    if(isOnFruit())
        getFruit();
    
    cleanWorld();
    return 0;
}