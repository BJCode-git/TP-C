#include <tps.h>

void dessine_carre(int x, int y, int h){
    tps_setColor(0,0,0);
    tps_fillRect(x,y,h,h);

}

/*
void dessine_carre_bis(){
    
}*/

int main(void){

    unsigned char alter = 0;
    unsigned short taille_w = 800,
                   l = 100;

    tps_createWindow("Damier",taille_w,taille_w);

    

    while (tps_isRunning()){

        tps_background(255,255,255);

        for(int x = 0; x<taille_w; x+=l){

            for(int y = 0; y<taille_w; y+=l){

                if(alter){
                    alter=0;
                    dessine_carre(x,y,l);
                }
                else
                    alter=1;
            }
            if(alter)
                alter=0;
            else
                alter=1;

        }

        tps_render();
    }
    
    tps_closeWindow();

    return 0;
}
