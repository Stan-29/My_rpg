/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_image_func_start_saves
*/
#include <criterion/criterion.h>

#include "defines.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "types.h"

#include "scene_manager/scene_manager.h"
#include "scene_manager/scene_manager_internal.h" // IWYU pragma: keep
#include "engine/engine.h"
#include "engine/engine_internal.h" // IWYU pragma: keep
#include "garbage_collector/garbage_collector.h"

#include "image_func/image_func.h"
#include "save/save.h"
#include "linked_list/linked_list.h"
#include "text/text.h"

#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

Test(image_func_go_to_save, basic_change_in_scene)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    scene_manager->sub_scene = SCENE_NONE;
    image_func_go_to_save(scene_manager, scene, engine);
    cr_assert(scene_manager->sub_scene == SCENE_SAVE);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(image_func_go_to_save, null_params)
{
    cr_assert(image_func_go_to_save(NULL, NULL, NULL) == ERROR);
}

Test(image_func_start_save1, basic_change_in_scene)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    save_path_tab[0] = "./saves/tests_start_save1.data";
    scene_manager->sub_scene = SCENE_SAVE;
    image_func_start_save1(scene_manager, scene, engine);
    cr_assert(scene_manager->sub_scene == SCENE_NONE);
    cr_assert(scene_manager->main_scene == SCENE_GAME);
    scene_manager_destroy(scene_manager);
    unlink(save_path_tab[0]);
    engine_destroy(engine);
}

Test(image_func_start_save1, null_params)
{
    cr_assert(image_func_start_save1(NULL, NULL, NULL) == ERROR);
}

Test(image_func_start_save2, basic_change_in_scene)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    save_path_tab[1] = "./saves/tests_start_save2.data";
    scene_manager->sub_scene = SCENE_SAVE;
    image_func_start_save2(scene_manager, scene, engine);
    cr_assert(scene_manager->sub_scene == SCENE_NONE);
    cr_assert(scene_manager->main_scene == SCENE_GAME);
    scene_manager_destroy(scene_manager);
    unlink(save_path_tab[1]);
    engine_destroy(engine);
}

Test(image_func_start_save2, null_params)
{
    cr_assert(image_func_start_save2(NULL, NULL, NULL) == ERROR);
}

Test(image_func_start_save3, basic_change_in_scene)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    save_path_tab[2] = "./saves/tests_start_save3.data";
    scene_manager->sub_scene = SCENE_SAVE;
    image_func_start_save3(scene_manager, scene, engine);
    cr_assert(scene_manager->sub_scene == SCENE_NONE);
    cr_assert(scene_manager->main_scene == SCENE_GAME);
    scene_manager_destroy(scene_manager);
    unlink(save_path_tab[2]);
    engine_destroy(engine);
}

Test(image_func_start_save3, null_params)
{
    cr_assert(image_func_start_save3(NULL, NULL, NULL) == ERROR);
}

Test(image_func_go_to_save, broken_save_files)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);
    FILE *file = NULL;

    save_path_tab[1] = "./saves/tests_broken_save2.data";
    cr_assert(mkdir(save_path_tab[1], 0755) == 0);
    cr_assert(image_func_go_to_save(scene_manager, scene, engine) == OK);
    rmdir(save_path_tab[1]);
    file = fopen(save_path_tab[1], "wx");
    cr_assert(file != NULL);
    fclose(file);
    cr_assert(image_func_go_to_save(scene_manager, scene, engine) == OK);
    file = fopen(save_path_tab[1], "w");
    fprintf(file, "%0300d", 0);
    fclose(file);
    cr_assert(image_func_go_to_save(scene_manager, scene, engine) == OK);
    unlink(save_path_tab[1]);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(image_func_start_save1, load_failure_goes_back_to_saves)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    scene_game_destroy(scene_manager->scene[SCENE_GAME]->game);
    scene_manager->scene[SCENE_GAME]->game = NULL;
    scene_manager->sub_scene = SCENE_SAVE;
    cr_assert(image_func_start_save1(scene_manager, scene, engine) == OK);
    cr_assert(scene_manager->main_scene == SCENE_MENU);
    cr_assert(scene_manager->sub_scene == SCENE_SAVE);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(image_func_go_to_save, preview_text_found_by_id)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);
    FILE *file = NULL;
    linked_list_t *texts = NULL;

    save_path_tab[0] = "./saves/tests_preview_save1.data";
    file = fopen(save_path_tab[0], "w");
    fprintf(file, "Chapter : 4\n");
    fclose(file);
    image_func_go_to_save(scene_manager, scene, engine);
    unlink(save_path_tab[0]);
    texts = scene_get_texts(scene_manager_get_current(scene_manager));
    texts = linked_list_get_next(texts);
    cr_assert(text_get_id(linked_list_get_data(texts)) == 1);
    cr_assert(text_contains(linked_list_get_data(texts), "Chapter : 4"));
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

