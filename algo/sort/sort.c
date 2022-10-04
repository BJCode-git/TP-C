
#include <stdio.h>
#include "sort.h"

int main(void) {

    int length;
    scanf("%d", &length);

    int t[length];
    for(int i = 0; i < length; i++)
    {
        scanf("%d", &t[i]);
    }
    sort(t, length);
    for(int i = 0; i < length; i++)
    {
        printf("%i ", t[i]);
    }
}