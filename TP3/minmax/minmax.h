#ifndef MIN_MAX
#define MIN_MAX

void minmax(int *t, int length, int *min, int *max){
    *min = __INT_MAX__;
    *max = -__INT_MAX__;

    for(int i = 0; i< length;i++){

        if(t[i]>*max)
            *max = t[i];
        if( t[i] < *min )
            *min = t[i];

    }

}

#endif