
#include <stdio.h>
#include <tps.h>

#include "list.h"
#include "game.h"
#include "key-events.h"
#include "ui.h"
#include "io.h"

#include "args.h"

/** @mainpage Document d'information
 *   
 * @section Résumé_général Résumé général
 * 
 * Ce document d'information a pour but de présenter le projet Shape Invaders.
 * 
 * 
 */

int main(int argc, char **argv) {

  game_state_t GS;
  game_state_new(&GS);

  parse_args(argc, argv, &GS.options);

  if(GS.options.load_path && !load(&GS))
  {
    fprintf(stderr, "Error while load save\n");
    exit(1);
  }
  else
    load_Options(&GS);
  

  printf ("difficulty = %d\n", GS.options.difficulty);
  printf ("save_path = %s\n", GS.options.save_path);
  printf ("isfixedx = %u\n", GS.options.is_fixed_x);
  printf ("height : %i x width : %i\n", GS.height, GS.width);

  

  (void) GS;
  star_game_window(&GS);

  if(GS.options.save_path)
  {
    if(!save(&GS))
    {
      fprintf(stderr, "Error while saving\n");
    }
  }


  // free all the memory
  /*
  object_t* obj;
  foreach(obj, GS.objects)
  {
    free(obj);
  }
  bullet_t* bullet;
  foreach(bullet, GS.bullets)
  {
    free(bullet);
  }*/
  ll_free(GS.bullets);
  ll_free(GS.objects);

  return 0;
}
