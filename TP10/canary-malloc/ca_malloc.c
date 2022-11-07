#include "ca_malloc.h"
#include <limits.h>

//#define SIZE_MAX (unsigned long) 18446744073709551615UL

void print(size_t n, void *p){
	char *octet =(char*) p;
	printf("\n");
	for(size_t i=0;i<n;i++){
		char o = (char) *(octet+i);
		printf("%u " ,(unsigned char) o);
	}
	
	printf("\n");
}


void* ca_malloc(size_t n){
	if (n==0) return NULL;

	void *p=NULL;
	p=malloc(n+24*sizeof(char));

	if(p==NULL) return NULL; 

	size_t *p_v = (size_t *) p;
	p_v[0]=n;
	p_v[1]= ULONG_MAX; //ULONG_MAX;

	p_v = (size_t *) &(((char *) p)[n+16] );
	*p_v = ULONG_MAX;
	

	//print(n+24,p);
	

	return p+16;

}


void ca_free(void *p){
	if(p==NULL) return;

	char *pv= p - 16;
	size_t n = *((size_t *) pv);

	//printf("taille retrouvee : %lu \n",n);

	if( *((size_t *) &pv[8]) != *((size_t *) &pv[16+n]) ){
		fprintf(stderr, "Overflow_error");
		
	}
	//print(8,&pv[8]);
	//print(8,&pv[n+16]);
	//print(n+24,p-16);
	
	free(p-16);
	
}
