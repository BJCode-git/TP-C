#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>
#include "fonctions.h"
#define min(a,b) (a <= b ? a : b)

void parse_mot(char *word, wchar_t ***chaine,int *debut){
	int i=0;
	char previous_space=1;
	char temp[35];
	size_t letter=0;

	while(word[i]!='\0'){

		temp[letter] = word[i];

		if( word[i]=='?' || word[i]=='!' || word[i] =='.' || word[i]=='\'' || word[i]=' '){

			if(previous_space==0){

				temp[letter]=' ';
				mbstowcs(chaine[*debut],temp,letter+2); 
				letter=0;
				(*debut)++;

			}

			previous_space=1;

		}
		else{

			previous_space=0;
			letter++;

		}

		i++;
	}

	if(previous_space==0){

		temp[letter]=' ';
		mbstowcs(chaine[*debut],temp,letter+2);
		(*debut)++;

	}

}

void parse(int argc,char **argv, wchar_t ***chaine,int *nb_element){
	
	for(int i =0; i<argc;i++){
		wprintf("%s ",argv[i]);
		parse_mot(argv[i],***chaine,nb_element);
	}
	wprintf("\n");
}

int main(int argc,char **argv){

	if(argc==1) return 1;
	

	setlocale (LC_CTYPE, "");

	FILE *dico=  fopen("liste.de.mots.francais.frgut.txt","rt, ccs=UTF-8");
	if(dico==NULL) return 1;

	wchar_t phrase[150][35];//phrase[199]=0; 

	int nb_element = 0;
	parse(argc-1, argv+1,&phrase, nb_element);

	for(int i =0;i<=nb_element;i++){
		if(!search(&phrase[i],&dico)){
			for(int j=0;j<=wcslen(phrase[i]);j++)
				putwchar(L"^");
		}
	}

	

	fclose(dico);

	return 0;
}
