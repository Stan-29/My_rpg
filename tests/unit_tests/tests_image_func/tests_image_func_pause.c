/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_image_func_pause
*/
#include <criterion/criterion.h>

#include "defines.h"
#include "scene/scene.h"
#include "types.h"

#include "scene_manager/scene_manager.h"
#include "scene_manager/scene_manager_internal.h" // IWYU pragma: keep
#include "engine/engine.h"
#include "engine/engine_internal.h" // IWYU pragma: keep
#include "garbage_collector/garbage_collector.h"

#include "image_func/image_func.h"

#include <SFML/System/Sleep.h>
#include <SFML/System/Time.h>

Test(image_func_go_to_pause, basic_change_in_scene)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    scene_manager->sub_scene = SCENE_NONE;
    image_func_go_to_pause(scene_manager, scene, engine);
    cr_assert(scene_manager->sub_scene == SCENE_PAUSE);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(image_func_go_to_pause, null_params)
{
    cr_assert(image_func_go_to_pause(NULL, NULL, NULL) == ERROR);
}

Test(image_func_back_to_menu, basic_change_in_scene)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    sfSleep(sfMilliseconds(50));
    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene_manager->sub_scene = SCENE_SETTINGS;
    sfSleep(sfMilliseconds(50));
    image_func_back_to_menu(scene_manager, scene, engine);
    sfSleep(sfMilliseconds(50));
    cr_assert(scene_manager->main_scene == SCENE_MENU);
    cr_assert(scene_manager->sub_scene == SCENE_NONE);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(image_func_back_to_menu, null_params)
{
    cr_assert(image_func_back_to_menu(NULL, NULL, NULL) == ERROR);
}
