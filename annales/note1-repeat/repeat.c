/*
#include <stdio.h>

int main(void){

    char s[50001];
    int n=0;
    fgets(s,50000,stdin);
    scanf("%i",&n);

    int i=0;
    while (s[i]!='\0')
    {
        for(int j=0;j<n;j++){
            putc(s[i],stdout);
        }
        i++;
    }
    printf("\n");

    return 0;
}
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXC 50000

void inverse(char *s,int n){

    char temp=0;
    int moitie = n/2;//n%2 ==0 ?  n/2 : (n+1)/2;
    FILE *f=fopen("log.txt","a");
    for(int i=0;i<=moitie;i++){
        fprintf(f,"swap %c et %c \n",s[i],s[n-i]);

        if(s[n-i]!='\0' && s[n-i]!='\n'){
            temp=s[n-i];
            s[n-i]=s[i];
            s[i]=temp;
        }

    }

    fprintf(f,"%s\n",s);
    fclose(f);

}

int main(int argc, char **argv){

    
    int n=0;
    char *p=NULL;

    if(argc!=3){

        char s[MAXC];
        fgets(s,MAXC,stdin);
        //scanf("%s",s);
        scanf("%i",&n);
        //printf("Scanf : %s, len : %i",s,(int) strlen(s));

        int l = strlen(s);
        if(n<0){
            //printf("inverse");
            inverse(s,l-1);
            FILE *f=fopen("log.txt","a");
            fprintf(f,"Version avec sdtin\n");
            fclose(f);
            n=-n;
        }
        p = (char *) calloc(n*l+1,sizeof(char));
        
        //if(p==NULL)
        //    printf("p est NULL\n");
        
        
        int j=0;
        for(int i=0;i<l;i++){
            for(int c=0;c<n;c++){
                if(s[i]!='\n')
                    p[j]=s[i];
                j++;
            }
        }

        p[n*l]='\0';

        
        //printf("%s\n",p);

    }
    else{

        n=atoi(argv[2]);
        int l = strlen(argv[1]);

        if(n<0){
            //printf("inverse");
            inverse(argv[1],l-1);
            n=-n;
        }
        
        p = (char *) calloc(n*l+1,sizeof(char));
        int j=0;
        for(int i=0;i<l;i++){
            for(int c=0;c<n;c++){
                p[j]=argv[1][i];
                j++;
            }
        }

        p[n*l]='\0';

    }

    printf("%s\n",p);
    free(p);
    return 0;
}



