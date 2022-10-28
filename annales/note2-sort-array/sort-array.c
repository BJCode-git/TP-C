#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

int main(int argc, char **argv){

	if(argc!=3)
		return 1;
	FILE *f1=fopen(argv[1],"r"),*f2=fopen(argv[2],"r");
	if(f1==NULL){
		return 2;
	}
	else if(f2==NULL){
		return 3;
	}

	double *t = calloc(10000,sizeof(double));
	int l=0;
	double temp=0;

	while(!feof(f1)){
		if(EOF!=fscanf(f1,"%lf",&temp))
			t[l]=temp;
		else
			return 4;
		l++;
	}

	t= realloc(t,l+1);

	Mysort(t,l);

	for(int i=0;i<l+1;i++){
		fprintf(f2,"%e\n",t[i]);
	}

	return 0;
}