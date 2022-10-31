#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <wchar.h>
#include "fonctions.h"
#define min(a,b) (a <= b ? a : b)

int main(int argc,char **argv){

	if(argc!=2){
		return 1;
	}
	setlocale (LC_CTYPE, "");//setlocale(LC_ALL, ".UTF-8");
	FILE *f=  fopen("liste.de.mots.francais.frgut.txt","rt, ccs=UTF-8");
	//FILE *file = fopen("log.txt","w+,ccs=UTF-8");

	//fwprintf(file,L"Recherche du mot \"%s\" f\n",argv[1]);
	if(f==NULL){
		return 1;
	} 

	size_t l = strlen(argv[1]);
	size_t l2 =0;

	wchar_t* argument = malloc((l+1)*sizeof(wchar_t));
	l= mbstowcs(argument,argv[1],l);//(unsigned char *) argv[1];
	argument[l]=L'\0';

	wchar_t  ligne[35]; //ligne[34]=L'\0';
	wchar_t *mots_similaires[10];

	size_t count_total = 0; 
	int cmp=1; 
	size_t n_ligne=0;
	//transform_str(argument);

	while(!feof(f)){

		n_ligne++;

		fgetws(ligne,35,f);
		ligne[wcscspn(ligne,L"\r\n")] = L'\0';

		l2 =wcslen(ligne);
		

		//fwprintf(file,L"\t ligne %lu, mot : %S | taille : %lu \n",n_ligne,ligne,l2);

		//cmp = cmpr_str(argument,ligne,file);//compare_string(argument,l,ligne,l2);
		cmp = mywcscmp(argument,ligne);//,&file);

		if(cmp==-1){

			//fwprintf(file,L"\t -> stop. %i \n",cmp);
			break;

		}
		else if(cmp==0){

			wprintf(L"Le mot \"%S\" existe.\n",argument);
			//fwprintf(file,L"Le mot \"%S\" existe. \n",argument);
			break;

		}
		else if(cmp==1){

			if(count_total<10){

				mots_similaires[count_total] = malloc((l2+1)*sizeof(wchar_t));
				//mots_similaires[count_total][l2]=L'\0';
				//wprintf(L"\t Ajout du mot : %S \n",ligne);
				wcscpy(mots_similaires[count_total],ligne);
		
			}

			count_total++;

		}
		////fwprintf(file,L"-> continue parcours. %i \n",cmp);

	}

	if(cmp==0){
		for(size_t i=0; i<count_total && i<10;i++){
			free(mots_similaires[i]);
		}
	}
	else if(count_total==0)
		wprintf(L"Le mot \"%S\" n'existe pas.\n",argument);
	else{
			for(size_t i=0; i< count_total && i<10;i++){
				wprintf(L"%S\n",mots_similaires[i]);
				free(mots_similaires[i]);
			}
			if (count_total ==11)
				wprintf(L"et 1 autre mot.\n");
			else if(count_total>10){
				wprintf(L"et %lu autres mots.\n",count_total-10);
			}
			
			
			//wprintf(L"mot ressemblant :%lu \n",count_total);
		
		

	}

	free(argument);
	fclose(f);
	//fclose(file);

	return 0;
}




/*
int main(int argc,char **argv){

	if(argc!=2){
		return 1;fclos
	}

	FILE *f=fopen("liste.de.mots.francais.frgut.txt","r,ccs=UNICODE"), \
	*file = fopen("log.txt","w,ccs=UNICODE");

	fprintf(file,"Recherche du mot \"%s\" f\n",argv[1]);
	if(f==NULL){
		return 1;
	} 

	//size_t l = strlen(argv[1]);
	size_t l2 =0;

	unsigned char* argument = (unsigned char *) argv[1];//(unsigned char *) argv[1];
	unsigned char  ligne[35];
	unsigned char* mots_similaires[10];

	size_t count_total = 0; 
	int cmp=1; 
	//transform_str(argument);

	while(!feof(f)){

		fgets((char*) ligne,35,f);
		ligne[strcspn((char*)ligne,"\r\n")] = '\0';  
		//transform_str(ligne);
		l2 =strlen((char*)ligne);
		

		fprintf(file,"\t %s \n",(char*)ligne);

		cmp = cmpr_str(argument,ligne,file);//compare_string(argument,l,ligne,l2);

		if(cmp==-1){

			fprintf(file,"\t -> stop. %i \n",cmp);
			break;

		}
		else if(cmp==0){

			printf("Le mot \"%s\" existe.\n",argv[1]);
			fprintf(file,"Le mot \"%s\" existe. \n",argv[1]);
			goto end;

		}
		else if(cmp==1){

			if(count_total<10){
				mots_similaires[count_total] = malloc((l2+1)*sizeof(unsigned char));
				mots_similaires[l2]='\0';
				strcpy((char*) mots_similaires[count_total],(char*)ligne);
				
			}

			count_total++;

		}
		fprintf(file,"\t -> continue parcours. %i \n",cmp);

	}

	if(count_total==0){
		printf("Le mot \"%s\" n'existe pas.\n",argv[1]);
	}
	else{
		for(size_t i=0; i<= min(count_total,9);i++){
			printf("%s\n",mots_similaires[i]);
			free(mots_similaires[i]);
		}
		if(count_total>9)
			printf("et %lu autres mots.\n",count_total-10);

	}

end:
	fclose(f);
	fclose(file);

	return 0;
}
*/

