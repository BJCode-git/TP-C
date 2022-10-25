#include <stdlib.h>
#include <stdio.h>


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

}