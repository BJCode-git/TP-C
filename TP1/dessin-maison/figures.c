#include <tps.h>

int main(void){

    tps_createWindow("Titre", 800, 600);

    while(tps_isRunning()) {

        // dessine ciel
        tps_background(255,255,255);
        
        //dessine herbe
        tps_setColor(73, 255, 47);
        tps_fillRect(0, 300, 800, 300);

        //dessine maison
        tps_setColor(255, 195, 0);
        tps_fillRect(200, 300, 400, 200);
        
        //dessine toit
        tps_setColor(199, 0, 57);
        tps_fillTriangle( 400,  200, 
                          200,  300, 
                          600,  300);

        tps_render();

    }

    tps_closeWindow();

    return 0;

}