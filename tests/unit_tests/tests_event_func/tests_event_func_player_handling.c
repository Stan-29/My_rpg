/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_event_func_player_handling
*/
#include <criterion/criterion.h>

#include "types.h"

#include "scene_manager/scene_manager.h"
#include "garbage_collector/garbage_collector.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "engine/engine.h"
#include "engine/engine_internal.h" // IWYU pragma: keep
#include "player/player_internal.h" // IWYU pragma: keep

#include "event_func/event_func.h"

Test(event_func_run, basic_run)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene = scene_manager_get_current(scene_manager);
    event_func_run(scene_manager, scene, engine);
    cr_assert(scene->game->player->state.requested == STATE_RUNNING);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_attack, basic_attack)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene = scene_manager_get_current(scene_manager);
    event_func_attack(scene_manager, scene, engine);
    cr_assert(scene->game->player->state.requested == STATE_ATTACKING);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}
