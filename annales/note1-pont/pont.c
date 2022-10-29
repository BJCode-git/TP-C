#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>


typedef  long ul;

unsigned char str_to_num(char *s, ul *r){
    int n =strlen(s);
    ul pow=1;

    for(int i =n-1;i>-1;i--){
        //printf("\t s[%i] = %c , size = %i\n",i,s[i],n);
        if('0'<=s[i] && s[i]<='9'){
            (*r)+= (s[i] - '0')*pow;
            pow*=10;
        }
        else
            return 42;
        
    }

    return 0;
}

int main(int argc, char **argv){

    if(argc!=4 && argc!=3)
        return 42;

    ul N=0,H=0;
    

    if(str_to_num(argv[1],&N) || str_to_num(argv[2],&H)){
        //printf("Erreur N = %lu ,H = %lu \n", N,H);
        return 42;
    }

    if(argc==3){
        //printf("Ok N = %lu ,H = %lu \n", N,H);
        ul prix=0;
        prix+=21534*N;
        prix+=N/72 * H*9047;
        printf("%ld",prix);
    }

    else{
        ul H2 =0;
        float prix = 0;
        float a = 0;

        if(str_to_num(argv[3],&H2))
            return 42;

        unsigned char g_plus_ht = 0;
        if(H > H2)
            g_plus_ht=1;

        H = H < H2 ? H2 -H : H -H2;
        a = (float) H /(float) N;

        //float d = sqrt(H*H+N*N);
        //printf("N %lu ,H %lu, D %f ,a %f ",N,H,d,a);
        //a corriger : partir du point le plus haut 
        prix = 21534*sqrt(H*H+N*N);

        if(N >= 72){
            if(g_plus_ht){
                for(ul i = 72;i<=N;i+=72){
                    prix+= 9047*i*a;
                    FILE *f=fopen("log.txt","a");
                    fprintf(f,"Poteau place a %li m, cout ; %f, a: %f || %f\n\n",i,9047*i*a,a,(float) H/N);
                    fclose(f);
                }
            }
            else{
                for(ul i = N-72;i>=0;i-=72){
                    prix+= 9047*i*a;
                    FILE *f=fopen("log.txt","a");
                    fprintf(f,"Poteau place a %li m, cout ; %f, a: %f || %f\n\n",i,9047*i*a,a,(float) H/N);
                    fclose(f);
                }
            }
        }

        prix = round(prix);
        printf("%ld",(ul) prix);

    }

    return 0;
}