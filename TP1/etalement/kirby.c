#include <kirby.h>

int main(void){

    createWorld();

    // on  va poser une pomme sur une case, tant qu'il y en a sur la première
    unsigned char n = 1;
    while (isOnFruit())
    {
        getFruit();
        
        // On se déplace jusqu'à atteindre une nouvelle case non atteinte précédemment
        for(unsigned char i=0; i<n;i++){
            move();
        }

        //on pose le fruit & on fait demi-tour
        putFruit();
        turnLeft();turnLeft();

        // on retourne à la première case
        for(unsigned char i=0; i<n;i++){
            move();
        }
        // on fait demi-tour, prêt à partir
        turnLeft();turnLeft();
        n++;
    }

    cleanWorld();
    
    return 0;
}