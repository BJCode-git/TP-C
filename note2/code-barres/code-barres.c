#include"parser.h"
#include <stdlib.h>
#include <stdio.h>
#include  <string.h>

int main(int argc, char **argv){

	FILE *sortie=stdout, *f;

	if(argc>3 || argc==1){
		//printf("Erreur arguments \n");
		return 1;
	}
	else if(argc==3){
		sortie = fopen(argv[2],"w");
	}
	f = fopen(argv[1],"r");
	if(f==NULL){
		//printf("Erreur fichier \n");
		return 2;
	}
	else if(sortie==NULL){
		return 3;
	}


	char ligne[2000];
	char out[500];

	fgets(ligne,2000,f);
	parser_return_type_t retour = parse(ligne,(char**)&out);

	if(retour==PARSER_OK)
		fprintf(sortie,"%s",out);


	return 0;
}