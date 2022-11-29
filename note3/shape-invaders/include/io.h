
#pragma once

#include "game.h"


/**
 * @defgroup IO IO
 * @{
 *
*/

/**
 * @brief save the state of the game in the file given in the option
 * 
 * @param GS 
 * @return 1 if successful, 0 otherwise
 */
int save(game_state_t *GS);

/**
 * @brief Load the game from the save given in the options
 * 
 * @param GS 
 * @return int 
 */
int load(game_state_t *GS);

void load_Options(game_state_t *GS);

/**@}*/
