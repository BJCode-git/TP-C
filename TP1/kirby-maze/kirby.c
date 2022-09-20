#include <kirby.h>
#include <stdio.h>

void turnRight(void){
  turnLeft();turnLeft();turnLeft();
}

void demi_tour(void){
  turnLeft();
  turnLeft();
}

int main(void){
  createWorld();
  setSpeed(50);

  while(!isOnFruit()){
    
    if(rightIsClear()){
        turnRight();
        goto move;
    }
    else if(frontIsClear())
      goto move;
    else if(leftIsClear()){
      turnLeft();
      goto move;
    }
    else
      demi_tour();

    move: move();
  }
  getFruit();
  
cleanWorld();

  return 0;
}
