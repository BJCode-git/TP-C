#pragma once 
#include "game.h"
/**
 * @defgroup UI UI Module
 * @{
 *
*/

/**
 * @brief Lance la fenêtre du jeu avec l'état initial donné
 * Cette fonction ouvre la fenêtre graphique et permet de jouer. Elle se termine lorsque la fenêtre est fermée
 * 
 * @param GS l'état du jeu initial
 */
void star_game_window(game_state_t *GS);



/**@}*/
