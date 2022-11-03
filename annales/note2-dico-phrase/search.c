#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>
#include "fonctions.h"
#define min(a,b) (a <= b ? a : b)

void parse_mot(const char *word, wchar_t **chaine,int *debut){

	int i=0;
	char previous_space=1;
	char temp[35];
	size_t letter=0;

	//wprintf(L"\n\tparse: %s \n",word);
	while(word[i]!='\0'){
		//wprintf(L"%c%i ",word[i],word[i]);

		temp[letter] = word[i];
		if( word[i]=='\''){
			//(word[i]=='?') || (word[i]=='!') || (word[i] =='.') || (word[i]=='\'') 
			temp[letter]='e';
			letter++;

			temp[letter]=' ';
			letter++;
			//wprintf(L"apostrophe lue \n");
		}


		if( word[i]==' ' || temp[letter]==' '){

			if(previous_space==0){

				//temp[letter]=' ';
				//letter++;
				temp[letter]='\0';
				chaine[*debut]=calloc((letter),sizeof(wchar_t));
				mbstowcs(chaine[*debut],temp,letter); 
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
	if(letter !=0){
		temp[letter]='\0';
		chaine[*debut]=calloc((letter+1),sizeof(wchar_t));
		mbstowcs(chaine[*debut],temp,letter); 
		(*debut)++;
	}
}

void parse(int argc,const char **argv, wchar_t **chaine,int *nb_element){
	
	for(int i =1; i<argc-1;i++){
		wprintf(L"%s ",argv[i]);
		parse_mot(argv[i],chaine,nb_element);
	}
	wprintf(L"%s\n",argv[argc-1]);
	parse_mot(argv[argc-1],chaine,nb_element);
}

int main(int argc,const char **argv){

	if(argc==1) return 1;
	

	setlocale (LC_CTYPE, "");
	

	FILE *dico=  fopen("liste.de.mots.francais.frgut.txt","rt, ccs=UTF-8");
	FILE *log=  fopen("log.txt","wt, ccs=UTF-8");
	if(dico==NULL) return 1;
	/*
	for(int i=0;i<argc;i++)
		fwprintf(log,L"%s ",argv[i]);
	*/

	//wchar_t phrase[150][35];//phrase[199]=0; 
	wchar_t **phrase=malloc(150*sizeof(wchar_t*));

	int nb_element = 0;
	parse(argc, argv,phrase, &nb_element);

	fwprintf(log,L"Argument: \n \t");
	for(int i=0;i<argc;i++)
		fwprintf(log,L"%s ",argv[i]);
	

	fwprintf(log,L"\nSlices: \n \t");
	for(int i=0;i<nb_element;i++)
		fwprintf(log,L"\"%S\" ",phrase[i]);
	

	
	wchar_t affiche_c = L' ';
	int li = 0;
	int reconnu=0;

	fwprintf(log,L"\nNon reconnu : \n \t");
	for(int i =0;i<nb_element;i++){
		li = mywcslen(phrase[i]);
		affiche_c = L' ';

		reconnu = search(phrase[i],&dico,&log);
		if(reconnu==0){
			fwprintf(log,L"%S ",phrase[i]);
			affiche_c= L'^';
			li = mywcslen(phrase[i]);
		}
		for(int j=0;j<li;j++)
			putwchar(affiche_c);
		putwchar(L' ');
		
		free(phrase[i]);
	}
	putwchar(L'\n');


	free(phrase);
	fclose(dico);
	fclose(log);

	return 0;
}
