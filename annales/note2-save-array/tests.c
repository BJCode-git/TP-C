#include "tps_unit_test.h"
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>

#include "array_io.h"
#include "array_io.h" // <- test de la double inclusion



int __remaining_alloc = -1;

void test_1()
{
    const double arr[] = {1, 2, 3};
    char filename[] = "test_1.txt";

    //create a file  with the given array
    int ok = save_array(arr, 3, filename);
    tps_assert(ok != 0);

    // open it to see if it contains what we expect
    FILE *in = fopen(filename, "r");
    double expected[3] = {};
    int read_cound = fscanf(in, "%lf %lf %lf", expected, expected + 1, expected + 2);
    tps_assert(read_cound == 3);
    tps_assert(fabs(expected[0] - arr[0]) < 0.00001);
    tps_assert(fabs(expected[1] - arr[1]) < 0.00001);
    tps_assert(fabs(expected[2] - arr[2]) < 0.00001);
    fclose(in);

    // delete it
    remove(filename);
}
void test_2()
{

    const double arr[] = {1, 2, 3};
    char filename[] = "/imposible n'existe pas/test_2.txt";

    // create a file
    FILE *f = fopen(filename, "w");
    if(f) fclose(f);


    // try to write inside
    int ok = save_array(arr, 3, filename);

    // there should be an error
    tps_assert(ok == 0);

    remove(filename);
}

int main(void)
{
  TEST(test_1);
  TEST(test_2);
}
