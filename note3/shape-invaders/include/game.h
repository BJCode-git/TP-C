#pragma once
#include "list.h"
#include "args.h"
#include <time.h>

/*
clock_t t; 
t = clock();
//do smthg
t = clock() - t;
long time_taken = t/CLOCKS_PER_SEC;
*/


/**
 * @defgroup Game Game Module
 * @{
 *
*/


#define COOLDOWN 1 // en seconde
#define FULL 3 // nb de balles

#define ll_get_objects(GS, i) ((object_t*)ll_get((GS)->objects, (i)))

#define it_object(it) ((object_t*)ll_iter_value(it))

/**
 * @brief Structure représentant une position à l'écran
 */
typedef struct position_t {
  /// @brief  Les coordonnées x et y à l'écran
  double x, y;
} position_t;

/**
 * @brief Enum représentant le type d'un objet
 * 
 */
typedef enum type_object {
  joueur,
  ennemi,
  bullet_normal,
  bullet_explosive,
  bullet_laser,
  speed_bonus,
  life_bonus,

}type_object;

/**
 * @brief Structure représentant un objet
 * 
 */
typedef struct object_t {
  /// @brief La position de l'objet à l'écran
  position_t pos;
  /// @brief Type de l'objet
  type_object type;
  /// radius of the object
  double radius;
} object_t;
/*
typedef struct bullet_t {
  /// @brief La position de l'objet à l'écran
  position_t pos;
} bullet_t; */



/**
 * @brief Structure représentant l'état complet du jeu
 * 
 */
typedef struct game_state_t {

  /// @brief La position du joueur
  position_t player_pos;

  /// @brief La vitesse du joueur
  double player_speed;

  /// @brief type de balle du joueur
  type_object type_bullet;

  /// @brief Le chargeur du joueur
  int player_chargeur;

  /// @brief horloge du cooldown du joueur
  clock_t cooldown_clock;

  /// @brief La liste des objets
  ll_list * objects;

  /// @brief La liste des balles
  ll_list * bullets;

  /// @brief Les options du jeu choisis au démarrage
  options_t options;

  /// @brief how many lifes the player has
  int life;
  /// @brief Score, how many objects the player has killed
  int score;

  /// @brief boost qui augmente la fqce d'apparition des ennemis avec le temps;
  int boost_fqce_apparition_ennemi;
  /// @brief temps mesuré à la derniere augmentation du boost de fréquence 
  clock_t clock; 

  int width, height; /// size of the window
} game_state_t;

void game_state_new(game_state_t *  GS);

/**
 * @brief Fonction qui met à jour l'état du jeu à chaque frame
 * 
 * @param GS l'état du jeu courant
 */
void update_game(game_state_t *GS);


// distance between two positions
double distancePos(position_t p1, position_t p2);

// distance between two positions
double distanceXY(double x1, double y1, double x2, double y2);

//get the square boundaries of the player
void get_player_square(game_state_t *GS, int *x1, int *y1, int *x2, int *y2);

/** @} */