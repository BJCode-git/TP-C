#include <tps.h>

int main(void){

    tps_createWindow("Grille", 800, 800);

  while(tps_isRunning()) {

    tps_background(255,255,255);
    tps_setColor(0,0,0);

    for(int x=0;x<800;x+=20){
        tps_drawLine(x,0,x,800);
    }

    for(int y=0;y<800;y+=20){
        tps_drawLine(0,y,800,y);
    }
    
    tps_render();
  }
  tps_closeWindow();
  return 0;
}