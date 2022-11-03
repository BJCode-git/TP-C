#ifndef FONCTIONS_H
#define FONCTIONS_H
#include <stdio.h>
#include <wchar.h>

/*
unsigned char transform(unsigned char a){
	if('a'<=a && a<='z')
		return a;
	else if(192<=a && a<=197){
		return 'a';
	}
	else if(a==199 || a==231){
		return 'c';
	}
	else if(200<=a && a<=203){
		return 'e';
	}
	else if(204<=a && a<=207){
		return 'i';
	}
	else if(210<=a && a<=214){
		return 'o';
	}
	else if(217<=a && a<=220){
		return 'u';
	}
	else if(224<=a && a<=229){
		return 'a';
	}
	else if(232<=a && a<=235){
		return 'e';
	}
	else if(236<=a && a<=239){
		return 'i';
	}
	else if(242<=a && a<=246){
		return 'o';
	}
	else if(249<=a && a<=252){
		return 'u';
	}
	
	else if('A'<=a && a<='Z'){
		return a+32;//a-'A'+'a'
	}

	return 'z';
}
*/
wchar_t minimize(wchar_t a){
	if(L'a'<=a && a<=L'z')
		return a;

	switch (a)
	{
	case L'à':
		return L'a';
	case L'á':
		return L'a';
	case L'â':
		return L'a';
	case L'ã':
		return L'a';
	case L'ä':
		return L'a';
	case L'æ':
		return L'a';
	case L'ç':
		return L'c';
	case L'é':
		return L'e';
	case L'è':
		return L'e';
	case L'ê':
		return L'e';
	case L'ë':
		return L'e';
	case L'ì':
		return L'i';
	case L'í':
		return L'i';
	case L'î':
		return L'i';
	case L'ï':
		return L'i';
	case L'ò':
		return L'o';
	case L'ó':
		return L'o';
	case L'ô':
		return L'o';
	case L'õ':
		return L'o';
	case L'ö':
		return L'o';
	case L'œ':
		return L'o';
	case L'ù':
		return L'u';
	case L'ú':
		return L'u';
	case L'û':
		return L'u';
	case L'ü':
		return L'u';	
	default:
		return 'A';
	}
}
/*
void transform_str(unsigned char *s){
	for(size_t i=0;s[i]!='\0';i++){
		s[i]=transform(s[i]);
	}
}
*/


/*
int compare_string(unsigned char *s1,size_t l1, unsigned char *s2, size_t l2,FILE *f){

	// retourne -1 si la chaine s1 < s2
	// 0 si s1 == s2 
	// 1 si s1 est contenue dans s2
	// +2 si s1 > S2
	
	int ret = 0;

	if(l2 <l1){
		ret = (int) s1[0] - (int) s2[0];
		fprintf(f,"\t\t %c != %c || %i \n",s1[0], s2[0],ret);
		return ret < 0 ? -1 : 2 ;
	}

	for(size_t i=0;i<l1;i++){
		if(s1[i]!=s2[i]){
			ret = (int) s1[i]- (int) s2[i];
			fprintf(f,"\t\t %c != %c || %i \n", s1[i],s2[i], ret);
			return ret < 0 ? -1 : 2 ;
		}
	}

	if(l1==l2){
		fprintf(f,"\t found %s == %s \n",(char*)s1, (char*)s2);
		return 0;
	}

	return 1;
}
*/
/*
int cmpr_str(unsigned char *s1, unsigned char *s2,FILE *f){
	// retourne -1 si la chaine s1 < s2
	// 0 si s1 == s2 
	// 1 si s1 est contenue dans s2
	// +2 si s1 > S2
	int ret = 3;
	size_t j=0,i=0;

	while(s1[i]!='\0' && s2[j]!='\0'  && ret!=0){
		if('a'>s1[i] || s1[i]>'z'){
			fprintf(f,"\t\t valeur non conforme de s1 %i, i= %lu , j = %lu \n",(int)s2[j],i,j);
			i++;
		}
		else if('a'>s2[j] || s2[j]>'z'){
			fprintf(f,"\t\t valeur non conforme de s2 %i, i= %lu , j = %lu \n",(int)s2[j],i,j);
			j++;
		}
		else{
			ret = (int) s1[i]- (int) s2[j];
			if(ret)
				ret = ret < 0 ? -1 : 2 ;
			i++;
			j++;
		}
	}

	if(ret==0){
		fprintf(f,"\t found %s == %s \n",(char*)s1, (char*)s2);
		return 0;
	}

	return ret;
}
*/
int mywcscmp(wchar_t *s1, wchar_t *s2){//,FILE **f){
	// retourne -1 si la chaine s1 < s2
	// 0 si s1 == s2 
	// 1 si s1 est contenue dans s2
	// +2 si s1 > S2

	int ret = 0;
	size_t i=0;
	wchar_t c1, c2;
	
	while(s1[i]!=L'\0' && s2[i]!=L'\0'){
		c1 = s1[i];
		c2 = s2[i];

		if(s1[i]<L'a' || L'z'<s1[i])
			c1= minimize(c1);
		
		if(s2[i]<L'a' || L'z'<s2[i])
			c2= minimize(c2);

		ret =  c1 - c2;

		if(s1[i] - s2[i] != 0 && ret==0)
			ret = 2;

		if(ret!=0){
			ret = ret < 0 ? -1 : 2 ;
			return ret;
		}
		i++;
	}

	if(s1[i]==L'\0' && s2[i]==L'\0'){
		//fwprintf(*f,L"\t found %S == %S \n",s1, s2);
		return 0;
	}

	else if(s1[i]==L'\0'){
		return 1;
	}

	//fwprintf(*f,L"\t retourne %i \n", ret);

	return 2;
}

#endif