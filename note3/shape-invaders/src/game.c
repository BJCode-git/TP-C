#include "game.h"
#include "key-events.h"
#include <tps.h>

#include <stdlib.h>

#define PLAYER_SIZE 50


void game_state_new(game_state_t * GS)
{
    GS->player_pos.x = 50;
    GS->player_pos.y = 250;
    GS->player_speed = 1.0;
    GS->life = 3;
    GS->score = 0;

    GS->player_chargeur = FULL;
    GS->cooldown_clock = clock();
    GS->type_bullet = bullet_normal;


    GS->objects = ll_create();
    GS->bullets = ll_create();
    
    
    GS->boost_fqce_apparition_ennemi =1;
    GS->clock = GS->cooldown_clock;

    GS->width = 800;
    GS->height = 600;
}

// distance between two positions
double distancePos(position_t p1, position_t p2)
{
  return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// distance between two positions
double distanceXY(double x1, double y1, double x2, double y2)
{
  return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

//get the square boundaries of the player
void get_player_square(game_state_t *GS, int *x1, int *y1, int *x2, int *y2)
{
  *x1 = GS->player_pos.x - PLAYER_SIZE / 2;
  *y1 = GS->player_pos.y - PLAYER_SIZE / 2;
  *x2 = GS->player_pos.x + PLAYER_SIZE / 2;
  *y2 = GS->player_pos.y + PLAYER_SIZE / 2;
}

void create_random_object(game_state_t *GS) {
  if(rand()%(100/ (GS->options.difficulty *GS->boost_fqce_apparition_ennemi )) == 0) {
    object_t *o = malloc(sizeof(*o));
    o->pos.x = 600;
    o->type =ennemi;
    o->pos.y = (int)(rand() % 500);
    o->radius = 20;
    ll_append(GS->objects, o);
  }
  // je mets des else if pour ne pas surcharge avec trop d'objets 
  // et ne pas avoir éventuellement à rajouter 3 objets lors d'un même appel à create_random_object
  else if(rand()%(150 * GS->options.difficulty )==0){
    object_t *o = malloc(sizeof(*o));
    o->type = life_bonus;
    o->pos.x = 600;
    o->pos.y = (int)(rand() % 500);
    o->radius = 20;
    ll_append(GS->objects, o);
  }
  else if(rand()%(150 * GS->options.difficulty )==0){
    object_t *o = malloc(sizeof(*o));
    o->type = speed_bonus;
    o->pos.x = 600;
    o->pos.y = (int)(rand() % 500);
    o->radius = 20;
    ll_append(GS->objects, o);
  }
}


void update_player_position(game_state_t *GS, unsigned long long delta) {
  if(!GS->options.is_fixed_x)
  {
    GS->player_pos.x += GS->player_speed*_direction_x*(delta/1000.0*200);
  }
  GS->player_pos.y += GS->player_speed*_direction_y*(delta/1000.0*200);
  if(GS->player_pos.y < PLAYER_SIZE/2)
  {
    GS->player_pos.y = PLAYER_SIZE/2;
    if(GS->options.wall_pass)
      GS->player_pos.y = GS->height -  PLAYER_SIZE/2;
  }
  if(GS->player_pos.x < PLAYER_SIZE/2)
  {
    GS->player_pos.x = PLAYER_SIZE/2;
    if(GS->options.wall_pass)
      GS->player_pos.x = GS->width -  PLAYER_SIZE/2;
  }
  if(GS->player_pos.x > GS->width - PLAYER_SIZE/2)
  {
    GS->player_pos.x = GS->width - PLAYER_SIZE/2;
    if(GS->options.wall_pass)
      GS->player_pos.x = PLAYER_SIZE/2;
  }
  if(GS->player_pos.y > GS->height - PLAYER_SIZE/2)
  {
    GS->player_pos.y = GS->height - PLAYER_SIZE/2;
    if(GS->options.wall_pass)
      GS->player_pos.y = PLAYER_SIZE/2;
  }
}



void update_objects(game_state_t *GS, unsigned long long delta) {

    //for(size_t i = 0; i < ll_size(GS->objects); i++) {
    for(ll_iter * it = ll_start(GS->objects);
       it != NULL; it = ll_iter_next(it))
    {
      object_t *obj = ll_iter_value(it);
      obj->pos.x -= 100*(delta/1000.0);
      if(obj->pos.x < -20)
      {
        ll_iter_remove(it);
        continue;
      }
    }
}

// resolve collision between the player and the objects
void resolve_player_collisions(game_state_t *GS) {

    for(ll_iter * it = ll_start(GS->objects);
       it != NULL; it = ll_iter_next(it))
    {
        object_t *obj = ll_iter_value(it);
        int x1, y1, x2, y2;
        get_player_square(GS, &x1, &y1, &x2, &y2);
        if(
            distanceXY(x1,y1, obj->pos.x, obj->pos.y) < obj->radius 
          || distanceXY(x1,y2, obj->pos.x, obj->pos.y) < obj->radius 
          || distanceXY(x2,y1, obj->pos.x, obj->pos.y) < obj->radius 
          || distanceXY(x2,y2, obj->pos.x, obj->pos.y) < obj->radius 
          || (
            obj->pos.x < x2 + obj->radius
            && obj->pos.x > x1 - obj->radius
            && obj->pos.y < y2 
            && obj->pos.y > y1
          )
          || (
            obj->pos.x < x2
            && obj->pos.x > x1
            && obj->pos.y < y2 + obj->radius
            && obj->pos.y > y1 - obj->radius
          )        )
        {
            if(obj->type==ennemi){
              GS->life--;
              if(GS->options.triche_active==1){
                GS->life++;
                GS->score++;
              }
            }
            else if(obj->type==life_bonus)
              GS->life++;
            else if(obj->type==speed_bonus)
              GS->player_speed*=1.2;
            ll_iter_remove(it);
            continue;
        }
    }
}

// resolve collision between the bullet and the objects
void resolve_bullets_collisions(game_state_t *GS) {

    for(ll_iter * it = ll_start(GS->objects);
      it != NULL; it = ll_iter_next(it))
    {
        object_t *obj = ll_iter_value(it);
       

          for(ll_iter * it_b = ll_start(GS->bullets);
          it_b != NULL; it_b = ll_iter_next(it_b))
          {
          
          object_t *bullet = ll_iter_value(it_b);
            /*
           int deflagration = bullet->type ==bullet_explosive ? 100 : 0;

            if(bullet->type==bullet_laser){
              int y_max = obj->pos.y + obj->radius, y_min = obj->pos.y - obj->radius;
              if( ( obj->type==ennemi && bullet->pos.y-15 <=y_max && y_max<=bullet->pos.y+15) || 
                  (obj->type==ennemi && bullet->pos.y-15 <=y_min && y_min<=bullet->pos.y+15) )
              {
                GS->score++;
                ll_iter_remove(it);
                ll_iter_remove(it_b);
                free(it_b);
                break;
              }
            }
            else if(
                distancePos(bullet->pos, obj->pos) < obj->radius + 5 + deflagration && obj->type==ennemi
            )
            {
                GS->score++;
                ll_iter_remove(it);
                //ll_iter_remove(it_b);
                if(bullet->type==bullet_normal){
                  ll_iter_remove(it_b);
                }
                free(it_b);
                break;
                  
            }
            */

            if(
                distancePos(bullet->pos, obj->pos) < obj->radius + 5 && obj->type==ennemi
            )
            {
                GS->score++;
                ll_iter_remove(it_b);
                free(it_b); //stop the iteration 
                ll_iter_remove(it);
                break;
            }

        }
    }
}

void update_bullet_type(game_state_t *GS){
  if(last_key_pressed!=SDLK_RETURN)
    return;

  printf("Changement de balles \n");
  if(GS->type_bullet >= bullet_laser)
    GS->type_bullet = bullet_normal;
  else
    GS->type_bullet++;

  for(ll_iter * it = ll_start(GS->bullets);
       it != NULL; it = ll_iter_next(it))
    {
      object_t *bullet = ll_iter_value(it);
      bullet->type = GS->type_bullet;
    }
}

void update_bullets(game_state_t *GS, unsigned long long delta) {
    static unsigned long long last_bullet_time = 0;
    last_bullet_time += delta;
    if(last_key_pressed == SDLK_SPACE && last_bullet_time > 100 && GS->player_chargeur>0)
    {
        last_bullet_time = 0;
        object_t *b = malloc(sizeof(*b));
        b->pos.x = GS->player_pos.x;
        b->pos.y = GS->player_pos.y;
        b->type = GS->type_bullet;
        b->radius =0;
        GS->player_chargeur--;
        ll_append(GS->bullets, b);
    }

    for(ll_iter * it = ll_start(GS->bullets);
       it != NULL; it = ll_iter_next(it))
    {
      object_t *bullet = ll_iter_value(it);
      bullet->pos.x += 500*(delta/1000.0);
      if(bullet->pos.x > 600)
      {
        ll_iter_remove(it);
        continue;
      }
    }
}

void update_game(game_state_t *GS)
{
    unsigned long long delta = tps_getDeltaTime();
    update_objects(GS, delta);
    update_player_position(GS, delta);
    //update_bullet_type(GS);
    update_bullets(GS, delta);
    resolve_player_collisions(GS);
    resolve_bullets_collisions(GS);
    create_random_object(GS);

    clock_t t; 
    t = clock();
    long time_taken = (t- GS->clock)/CLOCKS_PER_SEC; // en secondes
    // On augmente la fqe d'apparitions toutes les 5 s
    if(time_taken>=5){
      GS->boost_fqce_apparition_ennemi+=time_taken/5;
      GS->clock = t;
    }

    time_taken = (t- GS->cooldown_clock)/CLOCKS_PER_SEC;
    if(time_taken>=COOLDOWN){
      GS->cooldown_clock = t;
      GS->player_chargeur = FULL;
    }

}
