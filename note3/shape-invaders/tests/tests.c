#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/game.h"
#include "../include/io.h"
#include "../include/list.h"
#include "../include/args.h"
#include "tps_unit_test.h"

int __remaining_alloc = -1;

void test_save_load(void)
{
    game_state_t GS;
    game_state_new(&GS);
    GS.player_pos.x = 50;
    GS.player_pos.y = 250;
    GS.options.difficulty = 1;
    GS.options.is_fixed_x = 1;
    GS.options.save_path  = "test_save.bin",
    GS.options.load_path = NULL;

    // add 5 random objects
    for(int i = 0; i < 5; i++)
    {
      object_t *obj = malloc(sizeof(*obj));
      obj->pos.x = i;
      obj->pos.y = i;
      ll_append(GS.objects, obj);
    }

    save(&GS);

    game_state_t GS2;
    game_state_new(&GS2);
    GS2.options.load_path = "test_save.bin";
    load(&GS2);
    
    // check if GS2 is the same as GS
    tps_assert(GS2.player_pos.x == GS.player_pos.x);
    tps_assert(GS2.player_pos.y == GS.player_pos.y);
    tps_assert(GS2.options.difficulty == GS.options.difficulty);
    tps_assert(GS2.options.is_fixed_x == GS.options.is_fixed_x);
    tps_assert(strcmp(GS2.options.save_path, GS.options.save_path) == 0);
    tps_assert(ll_size(GS2.objects) == ll_size(GS.objects));

    for(size_t i = 0; i < ll_size(GS.objects); i++)
    {
      object_t *obj1 = ll_get(GS.objects, i);
      object_t *obj2 = ll_get(GS2.objects, i);
      tps_assert(obj1->pos.x == obj2->pos.x);
      tps_assert(obj1->pos.y == obj2->pos.y);
    }
  
}

void test_failed_save_load(void)
{
  game_state_t GS;
  game_state_new(&GS);
  GS.player_pos.x = 50;
  GS.player_pos.y = 250;
  GS.options.difficulty = 1;
  GS.options.is_fixed_x = 1;
  GS.options.save_path = "dossier qui n exsite pas/test.bin";
  GS.options.load_path = NULL;
  tps_assert(save(&GS) == 0);
}

int main(void)
{
  TEST(test_save_load);
  TEST(test_failed_save_load);
}
