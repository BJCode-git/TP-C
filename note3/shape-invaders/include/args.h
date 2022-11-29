#pragma once
#include <string.h>
/**
 * @defgroup Args Arg parser
 * @{
 *
*/
/**
 * @brief structur to store the set of options given when the game is started
 * 
 */
typedef struct options_t {
    int difficulty; /// the difficulty of the game
    int initial_life;
    int triche_active;
    int wall_pass;
    char *save_path; /// the path to the save file to save
    char *load_path; /// the path to the save file to load
    unsigned char is_fixed_x; /// if the x position of the player is fixed
} options_t;

/**
 * @brief parse the arguments given when the game is started
 * 
 * @return 0 if everything went well, 1 otherwise
 */

void printhelp(void);

int parse_args(int argc, char **argv, options_t *opt);

/**@}*/