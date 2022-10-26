#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define min(a,b) (a<b ? a : b)
//#include "letters.h"

typedef unsigned long long int ll;

typedef struct letters{
	struct letters* pere;
	struct letters** successeurs;
	char depth;
}letters;

letters* create_letter(letters *p){
	letters *l=malloc(sizeof(letters));
	l->depth=0;
	l->pere = p;
	l->successeurs=calloc(26,sizeof(letters*));
	for(unsigned char i=0;i<26;i++){
		l->successeurs[i]=NULL;
	}

	return l;
}

void rec_update_depth(letters *child){
	if(child->pere==NULL)
		return;
	else if(child->pere->depth <= child->depth){
		child->pere->depth++;
		rec_update_depth(child->pere);
	}
}

void add_letter(letters *l,int indice){
	l->successeurs[indice]= create_letter(l);
	l->depth++;
	rec_update_depth(l);
}

int rec_ajout_code(char *c,int i, letters *l){
	//FILE *f = fopen("log.txt","a");
	
	if(c[i]=='\0'){
		//fclose(f);
		return 1;
	}
	else if(!('A'<=c[i] && c[i]<='Z')){
		//fclose(f);
		return rec_ajout_code(c,i+1,l->successeurs[c[i]-'A']);
	}
	else{
		
		if(l->successeurs[c[i]-'A']==NULL){
			add_letter(l,c[i]-'A');
			/*
			for(int j=0;j<i;j++)
				fprintf(f,"\t");
			fprintf(f,"%s : %c / %i -> ajout\n",c,c[i], i);
			fclose(f);*/
			int ret = rec_ajout_code(c,i+1,l->successeurs[c[i]-'A']);
			return 0&& ret;
		}
		/*
		for(int j=0;j<i;j++)
				fprintf(f,"\t");
		fprintf(f,"%s : %c / %i -> existait \n",c,c[i], i);
		fclose(f);*/
		int ret = rec_ajout_code(c,i+1,l->successeurs[c[i]-'A']);
		return 1&& ret;
	}
}

void rec_free_letters(letters *l){
	//printf("free")
	if(l==NULL)
		return;
	for(unsigned char i=0;i<26;i++){	
		if(l->successeurs[i]!=NULL)
			rec_free_letters(l->successeurs[i]);
	}
	free(l->successeurs);
	free(l);
}



int main(void){

	unsigned int n =0;
	int triche=0;
	letters *alphabet = create_letter(NULL);
	char code[6];
	scanf("%u",&n);

	if(alphabet==NULL)
		return 1;

	for(unsigned int i=0;i<n;i++){
		scanf("%s",code);
		if(rec_ajout_code(code,0,alphabet)==1 && alphabet->depth>=4){
			triche=1;
			break;
		}
	}

	
	if(triche)
		printf("%s\n",code);
	else
		printf("-1\n");
	/*
	else 
		printf("pas de triche : last code : %s \n",code);


	printf("profondeur alphabet : %i",(int) alphabet->depth);
	printf("reponse dernier ajout : %i",rec_ajout_code(code,0,alphabet));
	*/
	rec_free_letters(alphabet);
	return 0;

}

/*

int main(void){

	size_t n =0;
	char **tab = NULL;
	char triche=0;
	char* tricheur=0;
	scanf("%lu",&n);

	tab = calloc(n,sizeof(char**));

	if( tab == NULL)
		return 1;

	//FILE *f =fopen("log.txt","w");
	for(size_t i=0;i<n;i++){
		tab[i]=malloc(6*sizeof(char));
		//tab[i][5]='\0';
		scanf("%s",tab[i]);
		//fprintf(f,"%s\n",tab[i]);
		//getchar();
		
		for(size_t j=0;j<i;j++){

			if (!strncmp(tab[j],tab[i],5)){
				tricheur = tab[j];
				triche= 1;
			}

		}

		if(triche)
			break;
		
	}
	//fclose(f);

	
	if(triche){
		
		char *code=NULL;
		code = decode(tricheur);
		printf("%s",code);
		free(code);
		
		printf("%s",tricheur);

	}

	else
		printf("-1");

	for(size_t i=0;i<n;i++)
		free(tab[i]);
	free(tab);
	return 0;

}*/