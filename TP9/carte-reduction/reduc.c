#include <stdlib.h>
#include <stdio.h>

int comp(int *a, int *b){
	if (*a > *b) return  1;
    else if (*a < *b) return -1;
    return 0;
}


int main(void){

	unsigned int n =0;
	int *tab = NULL;
	int tricheur=-1;
	int nb=0;
	scanf("%u",&n);

	tab = calloc(1000001,sizeof(int));
	if(tab==NULL)
		return 1;

	for(unsigned int i=0;i<n;i++){
		scanf("%i",&nb);
		if(tab[nb]!=0){
			tricheur=nb;
			break;
		}
		tab[nb]=1;

	}

	free(tab);
	printf("%i",tricheur);
	return 0;

}

/*
int main(void){

	unsigned int n =0;
	int *tab = NULL;
	int tricheur=-1;
	scanf("%u",&n);

	tab = calloc(n,sizeof(int));

	for(unsigned int i=0;i<n;i++){
		scanf("%i",&tab[i]);
		for(unsigned int j=0;j<i;j++){
			if(tab[j]==tab[i])
				tricheur = tab[j];
		}
		if(tricheur!=-1){
			break;
		}

	}

	free(tab);
	printf("%i",tricheur);
	return 0;

}*/