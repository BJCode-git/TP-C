#include "io.h"
#include "list.h"
#include <stdio.h>
#include <string.h>

#define WRITE_OR_FAIL(p, size, count, file) \
    do{ \
    if(fwrite(p, size, count, file) != count) \
    { fprintf(stderr, "Error while writing (function line %d)\n", __LINE__); return 0; }\
    } while(0)

#define READ_OR_FAIL(p, size, count, file) \
    do{ \
    if(fread(p, size, count, file) != count) \
    { fprintf(stderr, "Error while reading (function line %d)\n", __LINE__); return 0; }\
    } while(0)

int save_options(game_state_t *GS, FILE *out)
{
    WRITE_OR_FAIL(&GS->options.difficulty, sizeof(GS->options.difficulty), 1, out);
    WRITE_OR_FAIL(&GS->options.is_fixed_x, sizeof(GS->options.is_fixed_x), 1, out);

    size_t save_path_length = strlen(GS->options.save_path);
    WRITE_OR_FAIL(&save_path_length, sizeof(save_path_length), 1, out);
    WRITE_OR_FAIL(GS->options.save_path, save_path_length, 1, out);
    return 1;
}


int load_options(game_state_t *GS, FILE *in)
{
    READ_OR_FAIL(&GS->options.difficulty, sizeof(GS->options.difficulty), 1, in);
    READ_OR_FAIL(&GS->options.is_fixed_x, sizeof(GS->options.is_fixed_x), 1, in);

    size_t save_path_length;
    READ_OR_FAIL(&save_path_length, sizeof(save_path_length), 1, in);

    if(save_path_length > 0)
    {
        GS->options.save_path = malloc(save_path_length+1);
        if(GS->options.save_path == NULL) {
            fprintf(stderr, "Error while allocating memory in load_options\n");
            exit(1);
        }
        READ_OR_FAIL(GS->options.save_path, save_path_length, 1, in);
        GS->options.save_path[save_path_length] = '\0';
    }

    GS->options.load_path = NULL;
    
    return 1;
}



int save_pos(position_t *pos, FILE *out)
{
    WRITE_OR_FAIL(pos, sizeof(*pos), 1, out);
    return 1;
}

int save_speed(double *speed, FILE *out)
{
    WRITE_OR_FAIL(speed, sizeof(*speed), 1, out);
    return 1;
}

int load_pos(position_t *pos, FILE *in)
{
    READ_OR_FAIL(pos, sizeof(*pos), 1, in);
    return 1;
}

int load_speed(double *speed, FILE *in)
{
    READ_OR_FAIL(speed, sizeof(*speed), 1, in);
    return 1;
}

int save_objects(game_state_t *GS, FILE *out)
{
    size_t object_count = ll_size(GS->objects);

    WRITE_OR_FAIL(&object_count, sizeof(object_count), 1, out);

    object_t* obj;
    foreach(obj, GS->objects)
    {
        WRITE_OR_FAIL(obj, sizeof(object_t), 1, out);
    }
    return 1;
}

int load_objects(game_state_t *GS, FILE *in)
{
    size_t object_count;

    READ_OR_FAIL(&object_count, sizeof(object_count), 1, in);
    
    for(size_t i = 0; i < object_count; i++)
    {
        object_t *obj = malloc(sizeof(object_t));
        READ_OR_FAIL(obj, sizeof(object_t), 1, in);
        ll_append(GS->objects, obj);
    }
    return 1;
}

int save(game_state_t *GS)
{
    FILE *out = fopen(GS->options.save_path, "wb");
    if(out == NULL) {
        goto error;
        return 0;
    }
    if(   !save_pos(&GS->player_pos, out)
        || !save_speed(&GS->player_speed,out)
       || !save_objects(GS, out)
       || !save_options(GS, out))
    {
        goto error;
    }
    fclose(out); 
    return 1; 

    error:
    if(out)
        fclose(out); 
    return 0;
}

void load_Options(game_state_t *GS){
    GS->life=GS->options.initial_life;
}

int load(game_state_t *GS) {

    FILE *in = fopen(GS->options.load_path, "rb");
    
    
    if(   !load_pos(&GS->player_pos, in)
       || !load_speed(&GS->player_speed,in)
       || !load_objects(GS, in)
       || !load_options(GS, in))
    {
        goto error;
    }

    fclose(in);
    return 1;

    error:
    fclose(in);
    return 0;
}