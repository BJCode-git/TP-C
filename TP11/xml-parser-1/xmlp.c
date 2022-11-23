#include "xmlp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// enum qui sert à savoir si je suis en train de parser une balise de début, de fin ou un text
typedef enum read_type{
	tag_open,
	text,
	tag_close
} read_type;

parser_error_type_t parse(const char *filename, parser_info_t *info){

	FILE *f =fopen(filename,"r");
	if(f==NULL)
		return ERROR_UNABLE_TO_OPEN_FILE;
	
	char *read=malloc(100); // mot que je suis en train 
	int size=100;
	char c='\0'; // caractère lu
	read_type rt =text; // réprésente ce qui est lu (par défaut un texte) 

	int i=0; // indice du caractère courant du mot lu
	int space_lu=0; // indique si j'ai lu un espace

	while(!feof(f)){ // tant qu'on n'est pas à la fin du fichier
		c=fgetc(f); // on récupère le caractère courant

		if(c=='<' && rt!=tag_open){ // si je lis '<', je considère que je vais lire une balise ouvrante

			if(i!=0){
				read[i]='\0';
				info->handleText(read,info->data);
				i=0;
			}

			rt=tag_open;
		} // maintenant si je lis '/', et que j'ai déjà lu '< 'ça veut dire que je vais lire une balise fermante
		else if(c=='/' && i==0 && rt==tag_open){
			rt=tag_close;

		}
		else if(c=='>' && rt!=text){

			read[i]='\0'; // si j'arrive à '>' et que je lisais une balise, j'ai terminé de lire le mot

			if(rt==tag_open)
				info->handleOpenTag(read,info->data); // j'appelle la bonne fonction selon le type de la balise
			else
				info->handleCloseTag(read,info->data);

			// je remets les paramètres par défaut et je suis prêt à recommencer
			i=0;
			space_lu=0;
			rt=text;

		}
		else if(c==' ' && rt!=text) 
		//si je lis une balise, je vais m'arrêter de lire au premier espace rencontré
		// (pour ne pas afficher les attr)
			space_lu=1;
		else if(space_lu!=1 || rt==text){
			// finalement, tant que je n'ai pas rencntré d'espace ou tant que je lis un texte
			// je rajoute le carctère lu dans le mot à afficher
			if(i>=size){
				read =realloc(read,size+size/2);
				size+=size/2;
			}
			read[i]=c;
			i++;

		}

	}
	free(read);

	// si à la fin il ne me reste pas du texte à lire, le fichier était bien formé et tout va bien
	// sinon, c'est qu'il y a une balise qui a été mal fermée
	if(rt!=text){
		fprintf(stderr,"Unexpected end of tag (missing '>')");
		return ERROR_UNEXPECTED_END_OF_TAG;
	}

	return PARSER_OK;
	
}