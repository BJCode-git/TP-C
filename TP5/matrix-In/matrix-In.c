#include "matrix-In.h"


int ** matrixI1(int n){
    int** m=NULL;
    m= (int**) malloc(n*sizeof(int*));
    if(m==NULL)
        return NULL;
    
    unsigned char erreur_allocation=0;
    int i=0;

    for(i=0;i<n;i++){
        m[i] = calloc(n,sizeof(int));
        if(m[i]==NULL){
            erreur_allocation =1;
            break;
        }
        else
            m[i][i]=1;

    }

    if(erreur_allocation){
        for(int j=0;j<=i;j++){
            free(m[j]);
        }
        free(m);
        return NULL;
    }

    return m;

}

void matrixI2(int n, int *** mat){

    (*mat)= (int**) malloc(n*sizeof(int*));
    if((*mat)==NULL)
        return;
    
    unsigned char erreur_allocation=0;
    int i=0;

    for(i=0;i<n;i++){
        (*mat)[i] = calloc(n,sizeof(int));
        if((*mat)[i]==NULL){
            erreur_allocation =1;
            break;
        }
        else
            (*mat)[i][i]=1;

    }

    if(erreur_allocation){
        for(int j=0;j<=i;j++){
            free((*mat)[j]);
        }
        free((*mat));
        (*mat) = NULL;
    }

}

void freeMatrix(int n, int ** mat){
    for(int j=0;j<n;j++){
        free(mat[j]);
    } 
    free(mat);
}

