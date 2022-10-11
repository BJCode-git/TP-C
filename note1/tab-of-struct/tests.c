
#include "tps_unit_test.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "tab-of-struct.h"



void test_0(void)
{
    __remaining_alloc = -1; // Les allocations fonctionnent normalement

    char *names[] = {"Alice", "Bob", "Charlie"};
    short birth_years[] = {1990, 1991, 1992};
    long long ids[] = {123456999, 987654321, 123456789};
    student_t *tab = initTabOfStruct(3, names, birth_years, ids);
    tps_assert(!strcmp(tab[0].name, "Alice"));
    tps_assert(tab[0].birth_year == 1990);
    tps_assert(tab[0].id== 123456999);
    tps_assert(!strcmp(tab[1].name, "Bob"));
    tps_assert(tab[1].birth_year == 1991);
    tps_assert(tab[1].id == 987654321);
    tps_assert(!strcmp(tab[2].name, "Charlie"));
    tps_assert(tab[2].birth_year == 1992);
    tps_assert(tab[2].id == 123456789);
    freeTabOfStruct(3, tab);
}

void test_1(void) 
{
    __remaining_alloc = -1; // Les allocations fonctionnent normalement

    char *names[3];
    names[0] = malloc(6);
    strcpy(names[0], "Alice");
    names[1] = malloc(4);
    strcpy(names[1], "Bob");
    names[2] = malloc(8);
    strcpy(names[2], "Charlie");
    
    short birth_years[] = {1990, 1991, 1992};
    long long ids[] = {123456999, 987654321, 123456789};
    student_t *tab = initTabOfStruct(3, names, birth_years, ids);

    strcpy(names[0], "");
    strcpy(names[1], "");
    strcpy(names[2], "");

    tps_assert(!strcmp(tab[0].name, "Alice"));
    tps_assert(tab[0].birth_year == 1990);
    tps_assert(tab[0].id== 123456999);
    tps_assert(!strcmp(tab[1].name, "Bob"));
    tps_assert(tab[1].birth_year == 1991);
    tps_assert(tab[1].id == 987654321);
    tps_assert(!strcmp(tab[2].name, "Charlie"));
    tps_assert(tab[2].birth_year == 1992);
    tps_assert(tab[2].id == 123456789);
    freeTabOfStruct(3, tab);
    free(names[0]);
    free(names[1]);
    free(names[2]);
}

void test_2(void) {
    char *names[] = {"Alice", "Bob", "Charlie"};
    short birth_years[] = {1990, 1991, 1992};
    long long ids[] = {123456999, 987654321, 123456789};

    __remaining_alloc = 0; // On ne peut plus allouer de mémoire
    student_t *tab = initTabOfStruct(3, names, birth_years, ids);
    tps_assert(tab == NULL);
}

void test_3(void) {
    char *names[] = {"Alice", "Bob", "Charlie"};
    short birth_years[] = {1990, 1991, 1992};
    long long ids[] = {123456999, 987654321, 123456789};

    __remaining_alloc = 1; // On peut allouer une seule fois
    student_t *tab = initTabOfStruct(3, names, birth_years, ids);
    tps_assert(tab == NULL);
}
void test_4(void) {
    char *names[] = {"Alice", "Bob", "Charlie"};
    short birth_years[] = {1990, 1991, 1992};
    long long ids[] = {123456999, 987654321, 123456789};

    __remaining_alloc = 2; // On peut allouer deux fois
    student_t *tab = initTabOfStruct(3, names, birth_years, ids);
    tps_assert(tab == NULL);
}

void test_5(void)
{
    __remaining_alloc = -1; // Les allocations fonctionnent normalement

    char *names[] = {"", "", ""};
    short birth_years[] = {1990, 1991, 1992};
    long long ids[] = {123456999, 987654321, 123456789};
    student_t *tab = initTabOfStruct(3, names, birth_years, ids);
    tps_assert(!strcmp(tab[0].name, ""));
    tps_assert(tab[0].birth_year == 1990);
    tps_assert(tab[0].id== 123456999);
    tps_assert(!strcmp(tab[1].name, ""));
    tps_assert(tab[1].birth_year == 1991);
    tps_assert(tab[1].id == 987654321);
    tps_assert(!strcmp(tab[2].name, ""));
    tps_assert(tab[2].birth_year == 1992);
    tps_assert(tab[2].id == 123456789);
    freeTabOfStruct(3, tab);
}

void test_6(void)
{
    __remaining_alloc = -1; // Les allocations fonctionnent normalement

    
    char *names[100];
    short birth_years[100];
    long long ids[100];
    for(int i = 0; i < 100; i++) {
        names[i] = malloc(6);
        strcpy(names[i], "Alice");
        birth_years[i] = 1990+i;
        ids[i] = 123456999+i;
    }

    student_t *tab = initTabOfStruct(100, names, birth_years, ids);
    tps_assert(!strcmp(tab[0].name, "Alice"));
    tps_assert(tab[0].birth_year == 1990);
    tps_assert(tab[0].id== 123456999);
    tps_assert(!strcmp(tab[1].name, "Alice"));
    tps_assert(tab[1].birth_year == 1991);
    tps_assert(tab[1].id == 123456999+1);
    tps_assert(!strcmp(tab[99].name, "Alice"));
    tps_assert(tab[99].birth_year == 1990+99);
    tps_assert(tab[99].id == 123456999+99);
    freeTabOfStruct(100, tab);
    for(int i = 0; i < 100; i++) {
        free(names[i]);
    }
}


int main(int argc, char ** argv) {

  int test_idx = argc > 1 ? atoi(argv[1]) : -1;

  switch(test_idx){
    default:
    case 6:
    test_6();
    case 5:
    test_5();
    case 4:
    test_4();
    case 3:
    test_3();
    case 2:
    test_2();
    case 1:
    test_1();
    case 0:
    test_0();
  }

  return 0;
}
