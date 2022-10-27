#include "solveur.h"
#include <stdlib.h>


void sortir(Piece *depart, int **chemin, int *longueur){

	if(depart==NULL){
		*longueur=0;
		*chemin =NULL;
		return;
	}

	int distance_min=__INT_MAX__;
	Piece* temp=NULL;
	unsigned char i_min=0;
	int count = 0;
	*longueur=100;
	*chemin = calloc(100,sizeof(int));
	
	do{

		distance_min=__INT_MAX__;
		temp=NULL;
		i_min=0;

		for(unsigned char i=0;i<4;i++){

			if(depart->portes[i]!=NULL){
				if(depart->portes[i]->distance<distance_min){
					distance_min = depart->portes[i]->distance;
					temp = depart->portes[i];
					i_min = i;
				}	
			}

		}

		depart=temp;
		(*chemin)[count]=i_min;
		count++;

		if(count==*longueur){
			*chemin = realloc(*chemin,2*(*longueur)*sizeof(int));
			*longueur*=2;
		}


	}while(distance_min!=0 && depart!=NULL);
	
	*longueur = count;
	
}