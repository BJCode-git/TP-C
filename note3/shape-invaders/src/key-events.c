#include "key-events.h"
#include <tps.h>

int _direction_x = 0;
int _direction_y = 0;
int last_key_pressed = 0;

void onKeyDown(int keyPressed) {
    //if(keyPressed!=0) printf("DOWN %i\n", keyPressed);
    last_key_pressed = keyPressed;
    switch(keyPressed)
    {
    case SDLK_UP:
      _direction_y = -1;
      break;
    case SDLK_DOWN:
       _direction_y = 1;
      break;
    case SDLK_LEFT:
       _direction_x = -1;
      break;
    case SDLK_RIGHT:
       _direction_x = 1;
      break;
    }
  
}

void onKeyUp(int keyPressed) {
  last_key_pressed = 0;
  switch(keyPressed)
  {
  case SDLK_UP:
    _direction_y += 1;
    break;
  case SDLK_DOWN:
      _direction_y -= 1;
    break;
  case SDLK_LEFT:
      _direction_x -= -1;
    break;
  case SDLK_RIGHT:
      _direction_x -= 1;
    break;
  }
  keyPressed=0;
}