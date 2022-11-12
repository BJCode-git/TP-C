#include "parser.h"


char indice_dans_v1_key(char *mot){
	for(unsigned char i=0;i<code_v1.count;i++){
		if(strcmp(mot,code_v1.keys[i].code)==0)
			return code_v1.keys[i].key;
	}
	return '\0';
}

char indice_dans_v2_key(char *mot){
	for(unsigned char i=0;i<code_v2.count;i++){
		if(strcmp(mot,code_v2.keys[i].code)==0){
			return code_v2.keys[i].key;
		}
	}
	return '\0';
}

int determine_etirement(const char *start,int *code){
	int e=0;
	int k=0;
	for(int i=0;start[i]!='\0' && start[i]!=' ';i++){
		k++;
		if(k==4){
			e++;
			k=0;
		}
	}
	if(e==0){
		code=0;
		return e;
	}
	*code=2;
	if(start[5*e]=='#')
		*code=1;

	return e;
}

parser_return_type_t parse_code1(const char * str, char ** out,int etirement){
	//printf("%i", etirement);
	
	if(etirement==0){
		*out=NULL;
		return PARSER_ERROR_WRONG_START;
	}

	char mot[7];
	*out= calloc(50,sizeof(char));

	int j=0;
	int l_out=0;
	int k=0;

	for(int i=0;str[i]!='\0' && i<6*etirement;i+=etirement){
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


	for(int i=6*etirement;str[i]!='\0';i+=etirement){
		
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

parser_return_type_t parse(const char * str, char ** out){
	int code=0;
	int etirement= determine_etirement(str,&code);

	if(code!=2){
		return parse_code1(str,out,etirement);
	}
	else if(code==0)
		return PARSER_ERROR_WRONG_START;

	char mot[8];
	*out= calloc(50,sizeof(char));

	int j=0;
	int l_out=0;
	int k=0;



	mot[7]='\0';

	for(int i=6*etirement;str[i]!='\0';i+=etirement){
		
		mot[j]=str[i];
		j++;
		if(j>=4){
			mot[j]='\0';
			(*out)[k]= indice_dans_v2_key(mot);
			if(j==9){
				free(*out);
				*out=NULL;
				return PARSER_ERROR_WRONG_CODE;
			}
			if((*out)[k]!='\0'){
				j=0;
				k++;
				l_out++;
			}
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

//varkey2, taille max caractère=7 (taille 8)