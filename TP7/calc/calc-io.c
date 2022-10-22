#include "calc-io.h"
#include <math.h>
#include <stdio.h>

void printResult(double a, double b, char op){
    switch (op)
    {
    case '+':
        printf("%lf %c %lf = %lf",a,op,b, a+b);
        break;
    case '-':
        printf("%lf %c %lf = %lf",a,op,b,  a-b);
        break;
    case '/':
        printf("%lf %c %lf = %lf",a,op,b, a/b);
        break;
    case '*':
        printf("%lf %c %lf = %lf",a,op,b,  a*b);
        break;
    case '^':
        printf("%lf %c %lf = %lf",a,op,b, pow(a,b));
        break;
    
    }
}