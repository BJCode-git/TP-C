#include "parser.h"


char indice_dans_v1_key(char *mot){
	for(unsigned char i=0;i<code_v1.count;i++){
		if(strcmp(mot,code_v1.keys[i].code)==0)
			return code_v1.keys[i].key;
	}
	return '\0';
}

parser_return_type_t parse2(const char * str, char ** out){
	char mot[7];
	*out= calloc(50,sizeof(char));
	//char *tab=*out;
	short j=0;
	short l_out=0;
	short k=0;

	for(short i=0;str[i]!='\0' && i<6;i++){
		mot[j]=str[i];
		j++;
	}

	mot[6]='\0';
	(*out)[k]= indice_dans_v1_key(mot);
	if( (*out)[k]!='|' ){
		free(*out);
		*out=NULL;
		return PARSER_ERROR_WRONG_START;
	}
	j=0;


	for(short i=6;str[i]!='\0';i++){
		mot[j]=str[i];
		j++;
		if(j==6){
			(*out)[k]= indice_dans_v1_key(mot);
			if( (*out)[k]=='\0'){
				free(*out);
				*out=NULL;
				return PARSER_ERROR_WRONG_CODE;
			}
			j=0;
			k++;
			l_out++;
		}
	}

	if( (*out)[l_out-1]!='|'){
		free(*out);
		*out=NULL;
		return PARSER_ERROR_WRONG_END;
	}
	(*out)[l_out-1]='\0';

	return PARSER_OK;

}

int determine_etirement(const char *start){
	int e=0;
	int k=0;
	for(int i=0;start[i]!='\0' && start[i]!=' ';i++){
		k++;
		if(k==4){
			e++;
			k=0;
		}
	}
	return e;
}

parser_return_type_t parse(const char * str, char ** out){
	int etirement= determine_etirement(str);
	//printf("%i", etirement);
	
	if(etirement==0){
		*out=NULL;
		return PARSER_ERROR_WRONG_START;
	}

	char mot[7];
	*out= calloc(50,sizeof(char));
	//char *tab=*out;
	int j=0;
	int l_out=0;
	int k=0;
	int ignore=0;

	for(int i=0;str[i]!='\0' && i<6*etirement;i++){
		if(ignore!=0){
			ignore++;
			if(ignore==etirement)
				ignore=0;
			continue;
		}
		mot[j]=str[i];
		j++;
	}

	mot[6]='\0';
	(*out)[k]= indice_dans_v1_key(mot);
	if( (*out)[k]!='|' ){
		free(*out);
		*out=NULL;
		return PARSER_ERROR_WRONG_START;
	}
	j=0;


	for(int i=6;str[i]!='\0';i++){
		if(ignore!=0){
			ignore++;
			if(ignore==etirement)
				ignore=0;
			continue;
		}

		mot[j]=str[i];
		j++;
		if(j==6){
			(*out)[k]= indice_dans_v1_key(mot);
			if( (*out)[k]=='\0'){
				free(*out);
				*out=NULL;
				return PARSER_ERROR_WRONG_CODE;
			}
			j=0;
			k++;
			l_out++;
		}
	}

	if( (*out)[l_out-1]!='|'){
		free(*out);
		*out=NULL;
		return PARSER_ERROR_WRONG_END;
	}
	(*out)[l_out-1]='\0';

	return PARSER_OK;


}

