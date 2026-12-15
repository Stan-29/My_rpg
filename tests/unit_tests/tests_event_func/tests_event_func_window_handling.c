/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_event_func_window_handling
*/
#include <criterion/criterion.h>

#include "defines.h"
#include "types.h"

#include "scene_manager/scene_manager.h"
#include "garbage_collector/garbage_collector.h"
#include "scene/scene.h"
#include "engine/engine.h"
#include "engine/engine_internal.h" // IWYU pragma: keep

#include "event_func/event_func.h"

Test(event_func_exit, pause_from_game)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene = scene_manager_get_current(scene_manager);
    cr_assert(event_func_exit(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene_manager_get_sub_id(scene_manager), SCENE_PAUSE);
    cr_assert_eq(scene_manager_get_main_id(scene_manager), SCENE_GAME);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_exit, close_pause)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene_manager_set_scene(scene_manager, SCENE_PAUSE);
    scene = scene_manager_get_current(scene_manager);
    cr_assert(event_func_exit(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene_manager_get_sub_id(scene_manager), SCENE_NONE);
    cr_assert_eq(scene_manager_get_main_id(scene_manager), SCENE_GAME);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_exit, exit_on_null)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    cr_assert(event_func_exit(NULL, scene, engine) == ERROR);
    cr_assert(event_func_exit(scene_manager, NULL, engine) == ERROR);
    cr_assert(event_func_exit(scene_manager, scene, NULL) == ERROR);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_inventory, open_from_game)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene = scene_manager_get_current(scene_manager);
    cr_assert(event_func_inventory(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene_manager_get_sub_id(scene_manager), SCENE_INVENTORY);
    cr_assert_eq(scene_manager_get_main_id(scene_manager), SCENE_GAME);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_inventory, close_when_open)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene_manager_set_scene(scene_manager, SCENE_INVENTORY);
    scene = scene_manager_get_current(scene_manager);
    cr_assert(event_func_inventory(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene_manager_get_sub_id(scene_manager), SCENE_NONE);
    cr_assert_eq(scene_manager_get_main_id(scene_manager), SCENE_GAME);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_inventory, nothing_from_menu)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    cr_assert(event_func_inventory(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene_manager_get_sub_id(scene_manager), SCENE_NONE);
    cr_assert_eq(scene_manager_get_main_id(scene_manager), SCENE_MENU);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_inventory, nothing_from_pause)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene_manager_set_scene(scene_manager, SCENE_PAUSE);
    scene = scene_manager_get_current(scene_manager);
    cr_assert(event_func_inventory(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene_manager_get_sub_id(scene_manager), SCENE_PAUSE);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_inventory, inventory_on_null)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    cr_assert(event_func_inventory(NULL, scene, engine) == ERROR);
    cr_assert(event_func_inventory(scene_manager, NULL, engine) == ERROR);
    cr_assert(event_func_inventory(scene_manager, scene, NULL) == ERROR);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}
