/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** event_func_player_handling
*/
#include "defines.h"
#include "types.h"

#include "scene_manager/scene_manager.h" // IWYU pragma: keep
#include "engine/engine.h"
#include "scene/scene.h"

#include <SFML/Graphics/RenderWindow.h>

unsigned int event_func_exit(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    if (scene_manager_get_sub_id(scene_manager) == SCENE_NONE) {
        if (scene_manager_get_main_id(scene_manager) == SCENE_MENU)
            sfRenderWindow_close(engine_get_window(engine));
        if (scene_manager_get_main_id(scene_manager) == SCENE_GAME)
            scene_manager_set_scene(scene_manager, SCENE_PAUSE);
    } else {
        scene_manager_exit_sub(scene_manager);
    }
    return OK;
}

unsigned int event_func_inventory(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    unsigned int sub_id = SCENE_NONE;

    if (!scene_manager || !scene || !engine)
        return ERROR;
    sub_id = scene_manager_get_sub_id(scene_manager);
    if (sub_id == SCENE_INVENTORY) {
        scene_manager_exit_sub(scene_manager);
        return OK;
    }
    if (sub_id == SCENE_NONE &&
        scene_manager_get_main_id(scene_manager) == SCENE_GAME)
        scene_manager_set_scene(scene_manager, SCENE_INVENTORY);
    return OK;
}
