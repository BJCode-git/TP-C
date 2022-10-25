#include <stdlib.h>
#include <stdio.h>
typedef unsigned long long int ll;

int main(void){

	size_t n =0;
	ll *tab = NULL;
	char triche=0;
	ll tricheur=0;
	scanf("%lu",&n);

	tab = calloc(n,sizeof(ll));
	if( tab == NULL)
		return 1;

	for(size_t i=0;i<n;i++){

		scanf("%llu",&tab[i]);

		for(size_t j=0;j<i;j++){

			if (tab[j]==tab[i]){
				tricheur = tab[j];
				triche= 1;
			}

		}

		if(triche)
			break;
		
	}

	free(tab);
	if(triche)
		printf("%llu",tricheur);
	else
		printf("-1");

	return 0;

}