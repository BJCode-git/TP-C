#ifndef FONCTIONS_H
#define FONCTIONS_H
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>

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
	// +1 si s1 >= S2

	int ret = 2;
	size_t i=0,j=0;
	wchar_t c1, c2;
	
	while(s1[i]!=L'\0' && s2[j]!=L'\0'){
		c1 = s1[i];
		c2 = s2[j];

		if(s1[i]==L' '){
			i++;
			continue;
		}


		if(s1[i]<L'a' || L'z'<s1[i])
			c1= minimize(c1);
		
		if(s2[j]<L'a' || L'z'<s2[j])
			c2= minimize(c2);

		ret =  c1 - c2;

		if(s1[i] - s2[j] != 0)
			ret = 2;

		if(ret!=0){
			ret = ret < 0 ? -1 : 2 ;
			return ret;
		}
		i++;
		j++;
	}

	if(s1[i]==L'\0' && s2[i]==L'\0'){
		return 0;
	}

	return 1;
}

int search(wchar_t *argument,FILE **f){
	
	// retourne 1 si le mot existe
	// 0 sinon
	
	size_t l2 =0;

	wchar_t  ligne[35];

	size_t count_total = 0; 
	int cmp=1; 
	size_t n_ligne=0;

	while(!feof(*f)){

		n_ligne++;

		fgetws(ligne,35,*f);
		ligne[wcscspn(ligne,L"\r\n")] = L'\0';

		l2 =wcslen(ligne);
		
		cmp = mywcscmpv2(argument,ligne);

		if(cmp==-1){

			return 0;

		}
		else if(cmp==0){

			return 1;
		}

	}
	return 0;
}


#endif