#include <kirby.h>

int main(void){

    createWorld();
    
    turnLeft(); move();

    kb_fruit fruit;

    while(isOnFruit()){
        
        fruit = getFruit();

        if(isApple(fruit)){

        }
        else{
            
        }


    }

    cleanWorld();

    return 0;
}