#include "parser.h"
#include "calc-io.h"
#include <stdio.h>

int main(void){

    char line[100];
    double a,b;
    char op;
    fgets(line,100,stdin);
    parse(line,&a,&b,&op);
    printResult(a,b,op);


    return 0;
}