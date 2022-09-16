#include <kirby.h>
//#include <stdio.h>

int main(void){

    createWorld(); 

    kb_fruit fruit;

    turnLeft(); // rorientation vers le haut
    while(isOnFruit()){
        
        fruit = getFruit();

        if(isApple(fruit)){
            //printf("Le fruit est une pomme \n");

            turnLeft();turnLeft();turnLeft();
            //oriente Kirby vers la droite
            move();
            putFruit();
            //printf("Kirby a déposé la pomme à droite \n");

            turnLeft();turnLeft();
            move();
            // replace Kirby au milieu
           
            //réoriente Kiry vers le haut
            turnLeft();turnLeft();turnLeft();
        }
        else if(isBanana(fruit)){

            //printf("Le fruit est une banane \n");
            turnLeft();
            //oriente Kirby vers la gauche

            move();
            putFruit();
            //printf("Kirby a déposé la banane à gauche \n");

            turnLeft();turnLeft();
            move();
            // replace Kirby au milieu
           
            //réoriente Kirby vers le haut
            turnLeft();

        }

    }

    cleanWorld();

    return 0;
}