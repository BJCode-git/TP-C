#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define max(a,b) ( a<b ? b : a)

/*
!!!!!!!!!!!!!!!!!!!! Overflow error !!!!!!!!!!!!!!!!!!!!!!!!!!

Need to adapt et bring it to 0


*/



char decalage_droite(char chiffre,char clair){

    if(clair<=chiffre)
        return chiffre - clair;
    else
        return (chiffre - 'a') +1 + ('z'- clair);
}

// c  >> d
char shift_r(char c, char d){
    if( c - 'a' >=d)
        return c -d;
    else{
        d-= (c -'a') ;
        return 'z'- d;
    }
}


void crack(const char *cypher,const char* handshake,char *key){
    FILE *f=fopen("log.txt","w");
    fprintf(f,"cracking key ... \n");
    unsigned char j =0;

    for(unsigned char i=0;j<8;i++){
        
        if('a'<=cypher[i] && cypher[i]<='z'){
                key[j] =decalage_droite(cypher[i], handshake[j]);
            j++;
        }

        fprintf(f,"\t cypher[%i] = \"%c\" | handshake[%i] = \"%c\"\n",i,cypher[i],j-1,handshake[j-1]);
            
    }

    fprintf(f,"key cracked \n");
    fprintf(f,"key  = ");
    for(int i=0;i<9;i++)
        fprintf(f,"%i ",((int) key[i]));
    fprintf(f,"\n");
    fclose(f);

}

void decrypt(char *cypher,char* key,char *msg){
    unsigned int n=strlen(cypher);
    unsigned char c=0;
    for (unsigned int i = 0; i <= n; i++)
    {
        msg[i] = 0;
        if('a'<=cypher[i] && cypher[i]<='z'){
            //Texte[i] = (Chiffré[i] - Clés[i]) modulo 26
            msg[i]= shift_r(cypher[i],key[i%8]) ;
            c= c==9 ? 0 : c+1;
        }
        else
            msg[i]=cypher[i];
    }
    

}

/*
void crack(const char *cypher,const char* handshake,char *key){
    FILE *f=fopen("log.txt","w");
    fprintf(f,"cracking key ... \n");
    unsigned char j =0;

    for(unsigned char i=0;j<8;i++){
        
        if('a'<=cypher[i] && cypher[i]<='z'){
            key[j] = (abs(cypher[i] - handshake[j])% 26 + 'a');
            j++;
        }

        fprintf(f,"\t cypher[%i] = \"%c\" | handshake[%i] = \"%c\"\n",i,cypher[i],j-1,handshake[j-1]);
            
    }

    fprintf(f,"key cracked \n");
    fprintf(f,"key  = %s \n",key);
    fclose(f);

} 

void decrypt(char *cypher,char* key,char *msg){
    unsigned int n=strlen(cypher);
    unsigned int j=0;
    for (unsigned int i = 0; i <= n; i++)
    {
        msg[i] = 0;
        if('a'<=cypher[i] && cypher[i]<='z'){
            //Texte[i] = (Chiffré[i] - Clés[i]) modulo 26
            msg[i]=(abs(cypher[j] - key[i%8])%26 + 'a' );
            j++;
        }
        else
            msg[i]=cypher[i];
    }
    

}
 
 */

int main(void){

    char decalage[9]={0,0,0,0,0,0,0,0,0};//"aaaaaaaa";
    char handshake[9]="bonjourl";
    char cypher[10000];
    char clear[10000];

    fgets(cypher,10000,stdin);
    crack(cypher,handshake,decalage);//key);

    FILE *f=fopen("log.txt","a");
    fprintf(f,"cypher : \n %s \n",cypher);
    fclose(f);
    decrypt(cypher, decalage,clear); //key,clear);
    printf("%s",clear);
    

    return 0;
}