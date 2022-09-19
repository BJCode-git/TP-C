#include <stdio.h>

unsigned int aire(unsigned int largeur, unsigned int hauteur){
    return largeur*hauteur;
}

int main(void){

    unsigned int largeur, hauteur;
    printf("Largeur?");
    scanf("%i", &largeur);
    printf("\nLongueur? ");
    scanf("%i", &hauteur);
    printf("\nAire = %i",aire(largeur,hauteur));
    return 0;
}