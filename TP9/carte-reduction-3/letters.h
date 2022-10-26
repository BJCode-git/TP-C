#ifndef LETTER
#define LETTER
#include <stdlib.h>

typedef unsigned long long int ll;

typedef struct letters{
	struct letters* pere;
	struct letters** successeurs;
	char depth;
}letters;


letters* create_letter(letters *p);

void rec_update_depth(letters *child);

void add_letter(letters *l,unsigned char indice);

int rec_ajout_code(char *c,unsigned char i, letters *l);

void rec_free_letters(letters *l);


#endif