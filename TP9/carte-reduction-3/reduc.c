#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef unsigned long long int ll;
/*
ll getcode(void){
	ll pow =1;
	ll n=0;
	for(unsigned char i =0;i<5;i++){
		n+= pow*(getchar()-'A'+1);
		pow*=10;
	}
	getchar();
	return n;
}

char* decode(ll n){
	ll pow=10000;
	char *t=calloc(6,sizeof(char));
	t[5]='\0';
	for(char i =4;i>=0;i--){
		t[i] = (char) ((n/pow)%26 +1 + 'A');
		pow/=10;
	}
	return t;
}
*/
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
		/*
		char *code=NULL;
		code = decode(tricheur);
		printf("%s",code);
		free(code);
		*/
		printf("%s",tricheur);

	}

	else
		printf("-1");

	for(size_t i=0;i<n;i++)
		free(tab[i]);
	free(tab);
	return 0;

}