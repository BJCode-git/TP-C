#ifndef FONCTIONS_H
#define FONCTIONS_H
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>

size_t mywcslen(wchar_t *s1){
	size_t i=0;
	while((s1[i]!=L'?') && (s1[i]!=L'!') && (s1[i] !=L'.') && (s1[i]!=L'\'') && (s1[i]!=L' ') && (s1[i]!=L'\0') ){
		i++;
	}
	return i;

}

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

int mywcscmpv2(wchar_t *s1, wchar_t *s2){//,FILE **f){
	// retourne -1 si la chaine s1 < s2
	// 0 si s1 == s2 
	// +1 si s1 > S2

	int ret = 0;
	size_t i=0,j=0;
	wchar_t c1, c2;
	
	while(s1[i]!=L'\0' || s2[j]!=L'\0'){
		c1 = s1[i];
		c2 = s2[j];

		

		if( (s1[i]==L'?') || (s1[i]==L'!') || (s1[i] ==L'.') || (s1[i]==L'\'') || (s1[i]==L' ') || (s1[i]==L'-') ){
			i++;
			continue;
		}
		else if(s2[j]==L' ' || s2[j]==L'-'){
		    j++;
		    continue;
		}


		if(s1[i]<L'a' || L'z'<s1[i])
			c1= minimize(c1);
		
		if(s2[j]<L'a' || L'z'<s2[j])
			c2= minimize(c2);

		ret =  c1 - c2;

		if(s1[i] - s2[j] != 0 && ret==0)
			ret = 1;

		if(ret!=0){
			ret = ret < 0 ? -1 : 1 ;
			return ret;
		}
		i++;
		j++;
	}

	if(s1[i]==L'\0' && s2[j]=='\0') return 0;
	
	else if(s2[j]!=L'\0') return 2;
	
	return ret;
}

int mywcscmp(wchar_t *s1, wchar_t *s2){//,FILE **f){
	// retourne -1 si la chaine s1 < s2
	// 0 si s1 == s2 
	// 1 si s1 est contenue dans s2
	// +2 si s1 > S2

	int ret = 2;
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

		if(s1[i] - s2[i] != 0)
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

int search(wchar_t *argument,FILE **f, FILE **log){
	
	// retourne 1 si le mot existe
	// 0 sinon
	wchar_t  ligne[35];

	int cmp=1; 
	size_t n_ligne=0;
	fwprintf(*log,L"\t Recherche de \"%S\" \n",argument);
	while(!feof(*f)){

		n_ligne++;

		fgetws(ligne,35,*f);
		ligne[wcscspn(ligne,L"\r\n")] = L'\0';
		//fwprintf(*log,L"\t\t-> lu :\"%S\" \n",ligne);
		
		cmp = mywcscmpv2(argument,ligne);//mywcscmpv2(argument,ligne);
		//fwprintf(*log,L"\t\t cm \"%S\"\n",s1);

		if(cmp==-1){
			fwprintf(*log,L"\t\t %S!=%S \n",argument,ligne);
			fseek(*f,0,SEEK_SET);
			return 0;
		}
		else if(cmp==0){
			fwprintf(*log,L"\t\t %S==%S \n",argument,ligne);
			fseek(*f,0,SEEK_SET);
			return 1;
		}

	}
	fwprintf(*log,L"\t\"%S\" not found \n",argument);
	fseek(*f,0,SEEK_SET);
	return 0;
}


#endif