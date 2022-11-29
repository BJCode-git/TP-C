#include "space-to-tab.h"
#include <stdio.h>
#define max(a,b) a< b ? b :a

void left_shift(char *s, int j, int decalage,int l_fin){
	if(decalage==0)
		return;
	for(int i=j;i<=l_fin;i++){
		s[i-decalage]=s[i];
	}
	//s[l_fin-decalage]='\0';
}

void space_to_tab(char *s){
	int l=strlen(s);
	FILE *f =fopen("log.txt","w");
	//char *copy=calloc(l+1,sizeof(char));
	//copy[l]='\0';
	fprintf(f,"Entrée : \"%s\" \n",s);
	for(int i=0;i<l;i++){
		if((i+1)%8==0 && s[i]==' '){
			
			/**/
			int shift=0;
			fprintf(f,"\t i = %i \n",i);

			while(i-shift>=0){

				if(s[i-shift]!=' ' && s[i-shift]!='\0')
					break;
				
				fprintf(f,"\t \t shift = %i \n",shift);
				shift++;
			}

			shift = shift==0 ? shift : shift -1;
			s[i]='\t';
			
			fprintf(f,"\t left_shift = %i \n",shift);
			left_shift(s,i,shift,l);
			fprintf(f," \"%s\" \n",s);
		}
		

	}

	fclose(f);
}

/*
void space_to_tab2(char *s){
	int l=strlen(s);
	char *copy=calloc(l+1,sizeof(char));
	copy[l]='\0';

	int recopie_depuis=0;
	int i_premier_espace=0;
	int j=0;
	char c_precedent='\0';

	for(int i=0;i<=l;i++){

		if((i+1)%8==0 && s[i]==' '){
			s[i]='\t';
			for(;recopie_depuis<=i && recopie_depuis<=i_premier_espace;recopie_depuis++){
				copy[j]=s[recopie_depuis];
				j++;
			}
				s[i]='\t';
				recopie_depuis=i+1;
				i_premier_espace=i+1;
		}
		else if(c_precedent!=' ' && s[i]==' '){
			i_premier_espace=i;

		}
		else if(s[i]!=' '){
			i_premier_espace++;
		}

		c_precedent=s[i];
	}
	copy[j]='\0';

	strcpy(s,copy);
	free(copy);

}*/


/*
void space_to_tab(char *s){

	int l= strlen(s);
	unsigned char count_space=0; 

	char *copy=calloc(l+1,sizeof(char));
	copy[l]='\0';

	int j=0;
	for(int i=0;s[i]!='\0';i++){
		while(s[i]==' ' && count_space<8){
			count_space++;
			i++;
		}
		if(count_space==8){
			count_space=0;
			copy[j]='\t';
			//copy[j+1]='t';
			j+=1;
		}
		else if(count_space!=0 &&count_space!=8){
			for(unsigned char k=0;k<count_space;k++){
				copy[j]=' ';
				j++;
			}
			count_space=0;
		}
		if(s[i]!=' ' && s[i]!='\0'){
			copy[j]=s[i];
			count_space=0;
			j++;
		}
	}
	//printf("copy :\"%s\" \n",copy);
	copy[j]='\0';
	strcpy(s,copy);
	free(copy);

}*/