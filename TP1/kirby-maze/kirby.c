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

/*
int main() {

  createWorld();
  setSpeed(50);

  turnRight();
  for(int i=0; i<5;i++)
    move();

  turnLeft();
  for(int i=0; i<2;i++)
    move();

  turnLeft();
  for(int i=0; i<2;i++)
    move();

  turnRight();
  for(int i=0; i<2;i++)
    move();

  turnRight();
  move();

  turnLeft();
  for(int i=0; i<4;i++)
    move();

  turnLeft();
  move();

  turnRight();move();move();
  turnRight();move();
  turnLeft();move();
  turnRight();move();move();
  turnRight(); move();
  turnLeft();
  for(int i=0; i<3;i++)
    move();
  turnLeft();
  for(int i=0; i<3;i++)
    move();


  getFruit();
  cleanWorld();

  return 0;
}
*/