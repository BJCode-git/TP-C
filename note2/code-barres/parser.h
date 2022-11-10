#ifndef PARSER_H
#define PARSER_H
#include "types.h"
#include <string.h>
#include <stdio.h>

parser_return_type_t parse(const char * str, char ** out);
parser_return_type_t parse2(const char * str, char ** out);

#endif