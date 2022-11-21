#include "xmlp.h"

typedef enum read_type{
	tag_open,
	text,
	tag_close
} read_type;

parser_error_type_t parse(const char *filename, parser_info_t *info){
	FILE *f =fopen(filename,"r");
	if(f==NULL)
		return ERROR_UNABLE_TO_OPEN_FILE;
	
	char read[100];
	char c='\0';
	read_type rt =text;
	int i=0;
	int space_lu=0;

	while(!feof(f)){

		c=fgetc(f);
		if(c=='<'){

			if(i!=0){
				read[i]='\0';
				info->handleText(read,info->data);
				i=0;
			}

			rt=tag_open;
		}
		else if(c=='/' && rt==tag_open){
			//printf(" \n \t closing tag \n");
			rt=tag_close;

		}
		else if(c=='>' && rt!=text){

			read[i]='\0';

			if(rt==tag_open)
				info->handleOpenTag(read,info->data);
			else
				info->handleCloseTag(read,info->data);

			i=0;
			space_lu=0;
			rt=text;

		}
		else if(c==' ' && rt!=text)
			space_lu=1;
		else if(space_lu!=1 || rt==text){
			read[i]=c;
			i++;

		}

	}

	if(rt!=text){
		fprintf(stderr,"Unexpected end of tag (missing '>')");
		return ERROR_UNEXPECTED_END_OF_TAG;
	}

	return PARSER_OK;
	
}