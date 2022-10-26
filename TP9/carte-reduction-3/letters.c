#include "letters.h"

letters* create_letter(letters *p){
	letters *l=malloc(sizeof(letters));
	l->depth=0;
	l->pere = p;
	l->successeurs=calloc(26,sizeof(letters*));
	for(unsigned char i=0;i<26;i++){
		l->successeurs=NULL;
	}
}

void rec_update_depth(letters *child){
	if(child->pere==NULL)
		return;
	if(child->pere->depth < child->depth){
		child->pere->depth++;
		update_depth(child->pere);
	}
}

void add_letter(letters *l,unsigned char indice){
	l->successeurs[indice]= create_letter(l);
	l->depth++;
	update_depth(l);
}

int rec_ajout_code(char *c,unsigned char i, letters *l){
	if(c[i]=='\0')
		return 0;
	else{
		if(l->successeurs[c[i]-'A']==NULL){
			add_letter(l,c[i]-'A');
			return 1 && rec_ajout_code(c,i+1,l->successeurs[c[i]-'A']);
		}
		return rec_ajout_code(c,i+1,l->successeurs[c[i]-'A']);
	}
}

void rec_free_letters(letters *l){
	if(l==NULL)
		return;
	for(unsigned char i=0;i<26;i++){	
		if(l->successeurs[i]!=NULL)
			rec_free_letters(l->successeurs[i]!=NULL);
	}

	free(l);
}
