#include "array_io.h"

 
int save_array(const double *t, size_t n, char *path){
	if(path==NULL)
		return 0;
	
	FILE *f = fopen(path,"w");
	if(f==NULL)
		return 0;
	for(size_t i=0;i<n;i++){
		fprintf(f,"%e\n",t[i]);
	}

	fclose(f);
	return 1;
}