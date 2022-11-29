#pragma once
/**
 * @defgroup KeyEvent KeyEvent
 * @{
 *
*/


/// @brief stores the x direction of the player obtained from the keyboard
extern int _direction_x;

/// @brief stores the y direction of the player obtained from the keyboard
extern int _direction_y;


/**
 * @brief the last key pressed by the user
 */
extern int last_key_pressed;

/**
 * @brief updates the direction of the player according to the key pressed
 * 
 */
void onKeyDown(int keyPressed);
/**
 * @brief updates the direction of the player according to the key released
 * 
 */
void onKeyUp(int keyPressed);



/**@}*/