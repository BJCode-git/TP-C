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
    int moitie = n%2 ==0 ?  n/2 : (n+1)/2;
    for(int i=0;i<=moitie;i++){
        printf("swap %c et %c \n",s[i],s[n-i]);
        if(s[n-i]!='\0' && s[n-i]!='\n'){
            temp=s[n-i];
            s[n-i]=s[i];
            s[i]=temp;
        }
    }
}

int main(int argc, char **argv){

    
    int n=0;
    char *p=NULL;
    char flag_neg = 0;

    if(argc!=3){

        char s[MAXC];
        fgets(s,MAXC,stdin);
        //scanf("%s",s);
        scanf("%i",&n);
        //printf("Scanf : %s, len : %i",s,(int) strlen(s));

        flag_neg = n>= 0 ? 0 : 1;
        n = n >=0 ? n : -n; 

        int l = strlen(s);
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

        if(flag_neg){
            //printf("inverse");
            inverse(p,n*l-2);
        }
        //printf("%s\n",p);

    }
    else{

        n=atoi(argv[2]);
        flag_neg = n> 0 ? 0 : 1;
        n = n >0 ? n : -n; 

        int l = strlen(argv[1]);

        p = (char *) calloc((n-1)*l+1,sizeof(char));
        int j=0;
        for(int i=0;i<l-1;i++){
            for(int c=0;c<n;c++){
                p[j]=argv[1][i];
                j++;
            }
        }

        p[n*l]='\0';

        if(flag_neg){
            inverse(p,n*l-1);
        }

    }

    printf("%s\n",p);
    free(p);
    return 0;
}



