#include "ui.h"
#include "key-events.h"
#include <tps.h>


/**
 * @brief Affiche la page de présentation du jeu.
 * La fonction se termine lorsque le joueur démarre le jeu
 * 
 */
void opening_screen(void)
{
  while(tps_isRunning()) {
    tps_background(255,255,255);
    
    tps_setColor(0,0,0);
    tps_drawText(20, 20, "Appuyer sur Entré pour commencer ", 20);
    tps_render();
    if(tps_getKeyPressed() == SDLK_RETURN) break;
  }
}

/**
 * @brief Dessine le joueur
 * 
 * @param GS état du jeu courant
 */
void draw_player(game_state_t *GS)
{
  tps_setColor(0,0,0);
  int x1, y1, x2, y2;
  get_player_square(GS, &x1, &y1, &x2, &y2);
  tps_fillRect(x1, y1, x2-x1, y2-y1);
}

/**
 * @brief Dessine un objet
 * 
 * @param obj  l'objet à dessiner
 */
void draw_object(object_t *obj) {
  if(obj->type==ennemi)
    tps_setColor(255,0,0);
  else if(obj->type==life_bonus)
    tps_setColor(0,255,0);
  else
    tps_setColor(0,0,255);
  
  tps_fillEllipse(obj->pos.x, obj->pos.y, obj->radius,obj->radius);
}
void draw_bullet(object_t *obj) {
  tps_setColor(0,255,0);
  tps_fillTriangle(
    obj->pos.x, obj->pos.y, 
    obj->pos.x+30, obj->pos.y, 
    obj->pos.x+15, obj->pos.y+20);
}

/**
 * @brief Dessine l'ensemble des objets du jeu
 * 
 * @param GS 
 */
void draw_objects(game_state_t *GS) {
    for(ll_iter * it = ll_start(GS->objects);
       it != NULL; it = ll_iter_next(it))
    {
      draw_object(ll_iter_value(it));
    }
}


void draw_bullets(game_state_t *GS) {
    for(ll_iter * it = ll_start(GS->bullets);
       it != NULL; it = ll_iter_next(it))
    {
      draw_bullet(ll_iter_value(it));
    }
}

void closing_screen(game_state_t *GS)
{
  while(tps_isRunning()) {
    tps_background(255,255,255);
    
    tps_setColor(0,0,0);
    tps_drawText(20, 20, "Appuyer sur Entré pour quitter ", 20);

    char ending_text[200];
    sprintf(ending_text, "Bravo, vous avez un score de %d", GS->score);
    tps_drawText(20, 50, ending_text, 20);
    tps_render();
    if(tps_getKeyPressed() == SDLK_RETURN) break;
  }
}

void draw_life(game_state_t *GS) {
    tps_setColor(0,0,0);
    char life_text[100];
    sprintf(life_text, "Vie: %d", GS->life);
    tps_drawText(20, 20, life_text, 20);
}


void star_game_window(game_state_t *GS)
{

  tps_createWindow (
    "Shape invaders",
    GS->width, GS->height
  );

  opening_screen();

  while(tps_isRunning() && GS->life > 0) {
    tps_background(255,255,255);

    key_t k = tps_getKeyPressed();
    
    onKeyDown(k);
    update_game(GS);
    onKeyUp(k);
    
    draw_objects(GS);
    draw_bullets(GS);
    draw_player(GS);

    draw_life(GS);
    tps_render();
  }


  closing_screen(GS);

  tps_closeWindow();
}

