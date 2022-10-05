#include <stdlib.h>
#include <stdio.h>

typedef unsigned char uchar;

char est_palindrome(char *s, uchar n){
    uchar fin=n-1;
    //printf("entrée : %s \n",s);
    for(uchar i=0;i<n/2;i++){
        //printf("\t i : %i et fin -i : %i \n",i , fin-i);
        //printf("\t comparaison : %c et %c \n",s[i] , s[fin-i]);
        if(s[i]!=s[fin-i])
            return 0;
    }
    return 1;
}



uchar len(char *s){
    uchar l =0;
    while(s[l]!='\0')
        l++;
    return l;
}


void copy( char *source,char *destination,uchar *n ){
    uchar taille = *n;
    
    uchar j=0;
    for(uchar i=0; i<*n;i++){
        if('A'<=source[i] && source[i]<='Z'){
            destination[j] = source[i]+32;
            j++;
        }
        else if('a'<=source[i] && source[i]<='z'){
            destination[j] = source[i];
            j++;
        }
        else
            taille--;

    }
    *n=taille;
    destination[*n]='\0';
}


int main(int argc, char **argv){
    
    char *mot=NULL,buffer[255];
    uchar l=0;
    char est_pal=0;

    FILE *f = fopen("log.txt","a");

    if(argc==1){

        fgets(buffer,254,stdin);
        fprintf(f,"buffer : %s",buffer);

        l = len(buffer);
        fprintf(f,"taille : %i\n",l);

        mot = (char *) malloc(sizeof(char)*(l+1));
        copy(buffer,mot,&l);

        fprintf(f,"taille après copy : %i \n",l);
        fprintf(f,"mot : %s\n",mot);
        
        est_pal = est_palindrome(mot,l);

    }
    else{
        
        fprintf(f,"argument en entree \n");
        l = len(argv[1]);
        fprintf(f,"taille : %i\n",l);
        //printf(f,"buffer : %s",argv[1]);

        mot = (char *) malloc(sizeof(char)*(l+1));
        copy(argv[1],mot,&l);
        fprintf(f,"taille après copy : %i \n",l);
        fprintf(f,"mot : %s\n",mot);

        est_pal = est_palindrome(mot,l);

    }

    

    if(est_pal){
        printf("OUI");
        fprintf(f,"Sortie : OUI \n\n");
    }
    else{
        printf("NON");
        fprintf(f,"Sortie : NON \n\n");
    }
    

    free(mot);
    fclose(f);

    return 0;
}