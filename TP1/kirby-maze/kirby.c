#include <kirby.h>
#include <stdio.h>

int is_intersection(){
  int chemins_possibles = leftIsClear()+ rightIsClear() + frontIsClear();
  
  return chemins_possibles > 1;
}

void turnRight(void){
  turnLeft();turnLeft();turnLeft();
}

void demi_tour(void){
  turnLeft();
  turnLeft();
}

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
