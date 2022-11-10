#include "parser.h"


char indice_dans_v1_key(char *mot){
	for(unsigned char i=0;i<code_v1.count;i++){
		if(strcmp(mot,code_v1.keys[i].code)==0)
			return code_v1.keys[i].key;
	}
	return '\0';
}

parser_return_type_t parse(const char * str, char ** out){
	char mot[6];
	short j=0;
	short l_out=0;

	for(short i=0;str[i]!='\0';i++){
		mot[j]=str[i];
		if(j==5){
			*(out[j]) = indice_dans_v1_key(mot);
			if( *(out[j])=='\0')
				return PARSER_ERROR_WRONG_CODE;
			j=0;
			l_out++;
		}
	}

	out[l_out]='\0';

	if((*out[0])!='|'){
		return PARSER_ERROR_WRONG_START;
	}
	else if((*out[l_out-1])!='|'){
		return PARSER_ERROR_WRONG_END;
	}
	/*
	else if(j!=0){
		return PARSER_ERROR_WRONG_END;
	}*/

	return PARSER_OK;

}