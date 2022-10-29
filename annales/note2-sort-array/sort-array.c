#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

//#include "tps_unit_test.h"

int main(int argc, char **argv){

	if(argc!=3)
		return 1;

	FILE *f1=fopen(argv[1],"r"),*f2=fopen(argv[2],"w");

	if(f1==NULL){
		fclose(f2);
		return 2;
	}
	else if(f2==NULL){
		fclose(f1);
		return 3;
	}

	double *t = calloc(10000,sizeof(double));
	int l=0,verif=0;
	//double temp=0;
	char string[30], *endptr=NULL;

	do{

		if(NULL==fgets(string,30,f1))
			break;
		t[l]= strtod(string,&endptr);

		if(string != endptr){
			//t[l]=temp;
			printf("\t ligne lue n°%i, t[%i] = %lf \n",l,l,t[l]);
			//printf("t[l] =  %lf \n",temp);
			verif++;
		}

		l++;

	}while(!feof(f1));

	if(verif!=l || l==0){
		printf("l = %i ; verif = %i \n",l, verif);
		fclose(f1);
		fclose(f2);
		free(t);
		return 4;
	}

	t= realloc(t,l*sizeof(double));

	Mysort(t,l);
	//qsort(t,l,sizeof(double), cmp);
	//printf("l = %i \n",l);
	for(int i=0;i<l;i++){
		//printf("t[%i] =  %lf \n",i,t[i]);
		fprintf(f2,"%e\n",t[i]);
	}

	fclose(f1);
	fclose(f2);
	free(t);

	return 0;
}