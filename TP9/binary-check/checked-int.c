#include "checked-int.h"
#include <stdio.h>
#define min(a,b) (a<b ? a : b) 


uint64_t ci_encode(uint32_t value){
    uint64_t n = 0;
    *((uint32_t*) (&n)) = value;
    *(((uint32_t*) (&n))+1) = value;
    return n;
}
int ci_check(uint64_t value){
    return ( *((uint32_t*) (&value)) == *(((uint32_t*) (&value))+1));
}

uint32_t ci_decode(uint64_t value, int *ok){
    
    if(ci_check(value)){
        if(ok!=NULL)
            *ok= 1;
        return *((uint32_t*) (&value));
    }
    else{
        if(ok!=NULL)
            *ok = 0;
        return  min( *((uint32_t*) (&value)) , *(((uint32_t*) (&value))+1) );
    }
}