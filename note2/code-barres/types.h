#ifndef TYPES_HEADER_FILE
#define TYPES_HEADER_FILE

#include <stdlib.h>

typedef struct barkey_t {
    char * code;
    char key;
} barkey_t;

typedef struct barcode_t {
    const barkey_t * keys;
    size_t count;
} barcode_t;

extern const barcode_t code_v1;
extern const barcode_t code_v2;


typedef enum parser_return_type_t {
    PARSER_OK = 0,
    PARSER_ERROR_WRONG_START = 1,
    PARSER_ERROR_WRONG_END = 2,
    PARSER_ERROR_WRONG_CODE = 3
} parser_return_type_t;


#endif