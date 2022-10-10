#ifndef SWAP
#define SWAP

void swap(void* a, void*b, size_t size){
    unsigned char *t1=(unsigned char*) a,*t2= (unsigned char*) b;
    unsigned char temp= 0;
    for(size_t i=0;i<size;i++){

        temp =  t1[i];
        t1[i]=t2[i];
        t2[i]=temp;

    }
}

#endif