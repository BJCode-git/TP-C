#include <kirby.h>

void demi_tour_sur_place(){
    turnLeft(); 
    turnLeft();
}

void retour_arriere(){
    //demi-tour sur place
    demi_tour_sur_place();
    move();
    demi_tour_sur_place();
    //retour à l'orientation initiale
}

int main(void){

    createWorld();
    setSpeed(50);

    while(true){
        if(isOnFruit()){
            
            // Si on a trouvé la banane c'est gagné
            if(isBanana(getFruit()))
                break;

            // Sinon par défaut on garde la même direction 
            // pour suivre le chemin 
            move();

        }
        else{
            
            // On rebrousse chemin à la case précédente où il y avait a pomme
            retour_arriere();
            // On change de direction et on tente la chance ailleurs
            turnLeft();
            move();
        }
    }


    cleanWorld();
    return 0;
}