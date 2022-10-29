#include <stdio.h>
#include <stdlib.h>

//#include "tps_unit_test.h"

int main(int argc, char **argv){

	if(argc!=3)
		return 1;

	FILE *f1=fopen(argv[1],"r"),*f2=fopen(argv[2],"w");

	if(f1==NULL){
		fclose(f2);
		return 1;
	}
	else if(f2==NULL){
		fclose(f1);
		return 1;
	}

	float t = 0;
	int l=0,verif=0;
	//double temp=0;
	char string[30], *endptr=NULL;

	do{

		if(NULL==fgets(string,30,f1))
			break;
		t= strtod(string,&endptr);

		if(string != endptr){
			//t[l]=temp;
			//printf("\t ligne lue n°%i, t[%i] = %lf \n",l,l,t[l]);
			t = t * 1.8 + 32;
			fprintf(f2,"%.2f\n",t);
			//printf("t[l] =  %lf \n",temp);
			verif++;
		}

		l++;

	}while(!feof(f1));

	fclose(f1);
	fclose(f2);

	if(verif!=l || l==0){
		remove(argv[2]);
		return 4;
	}

	return 0;
}