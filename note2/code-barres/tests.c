
#include "tps_unit_test.h"
#include "parser.h"
#include "types.h"

#include <stdio.h>
#include <time.h>
#include <string.h>


TEST_INIT_GLOBAL

int note;

void test_parse_1(void)
{
  char * decoded;
  parser_return_type_t ret = parse("#### ##  # ##### #", &decoded);
  tps_assert(ret == PARSER_OK);
  tps_assert(strcmp(decoded, "R") == 0);
  free(decoded);
}

void test_parse_error_1(void)
{
  char * decoded;
  parser_return_type_t ret = parse("#### #######  # ##### #", &decoded);
  tps_assert(ret == PARSER_ERROR_WRONG_CODE);
  tps_assert(decoded == NULL);
}

void test_parse_error_2(void)
{
  char * decoded;
  parser_return_type_t ret = parse("#### ##  # ####", &decoded);
  tps_assert(ret == PARSER_ERROR_WRONG_END || ret == PARSER_ERROR_WRONG_CODE);
  tps_assert(decoded == NULL);
}
void test_parse_error_3(void)
{
  char * decoded;
  parser_return_type_t ret = parse("# ### ##  # ##### ", &decoded);
  tps_assert(ret == PARSER_ERROR_WRONG_START);
  tps_assert(decoded == NULL);
}




int main(int argc, char **argv)
{
  int test_idx = argc > 1 ? atoi(argv[1]) : -1;

  switch(test_idx){
    default:
  case 1:
      TEST(test_parse_error_1);
      TEST(test_parse_error_2);
      TEST(test_parse_error_3);

        __attribute__((fallthrough));
  case 0:
      TEST(test_parse_1);
  }
  return 0;
}
