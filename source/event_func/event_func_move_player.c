/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** event_func_move_player
*/
#include "defines.h"
#include "types.h"

#include "scene_manager/scene_manager.h" // IWYU pragma: keep
#include "engine/engine.h"
#include "scene/scene.h"

#include <SFML/System/Vector2.h>

static unsigned int move_player(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine, sfVector2f *dir)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    scene_update_player_dir(scene, dir);
    return OK;
}

unsigned int event_func_move_up(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    return move_player(scene_manager, scene, engine, &(sfVector2f){0, -1});
}

unsigned int event_func_move_down(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    return move_player(scene_manager, scene, engine, &(sfVector2f){0, 1});
}

unsigned int event_func_move_left(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    return move_player(scene_manager, scene, engine, &(sfVector2f){-1, 0});
}

unsigned int event_func_move_right(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    return move_player(scene_manager, scene, engine, &(sfVector2f){1, 0});
}
