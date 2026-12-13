/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_scene_game
*/
#include <criterion/criterion.h>

#include "defines.h"
#include "types.h"

#include "engine/engine.h"
#include "engine/engine_internal.h" // IWYU pragma: keep
#include "event_func/event_func.h"
#include "garbage_collector/garbage_collector.h"
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "scene_manager/scene_manager.h"

Test(scene_game_create, default_progress)
{
    scene_t *scene = scene_create(SCENE_GAME);

    cr_assert_eq(scene->game->progress.chapter, STARTING_CHAPTER);
    cr_assert_eq(scene->game->progress.play_time, 0);
    cr_assert_float_eq(scene->game->play_timer, 0, 0.001);
    scene_destroy(scene);
}

Test(scene_game_update_time, whole_seconds_are_counted)
{
    scene_t *scene = scene_create(SCENE_GAME);

    scene_game_update_time(scene->game, 2.5f);
    cr_assert_eq(scene->game->progress.play_time, 2);
    cr_assert_float_eq(scene->game->play_timer, 0.5f, 0.001);
    scene_destroy(scene);
}

Test(scene_game_update_time, small_steps_are_cumulated)
{
    scene_t *scene = scene_create(SCENE_GAME);

    scene_game_update_time(scene->game, 0.6f);
    cr_assert_eq(scene->game->progress.play_time, 0);
    scene_game_update_time(scene->game, 0.6f);
    cr_assert_eq(scene->game->progress.play_time, 1);
    cr_assert_float_eq(scene->game->play_timer, 0.2f, 0.001);
    scene_destroy(scene);
}

Test(scene_game_update_time, null_or_negative_dt_changes_nothing)
{
    scene_t *scene = scene_create(SCENE_GAME);

    scene_game_update_time(scene->game, 0);
    scene_game_update_time(scene->game, -5);
    cr_assert_eq(scene->game->progress.play_time, 0);
    cr_assert_float_eq(scene->game->play_timer, 0, 0.001);
    scene_destroy(scene);
}

Test(scene_game_update_time, update_time_on_null)
{
    scene_game_update_time(NULL, 1);
}

Test(scene_update, update_counts_play_time)
{
    scene_t *scene = scene_create(SCENE_GAME);

    scene_update(scene, 1.5f);
    cr_assert_eq(scene->game->progress.play_time, 1);
    scene_destroy(scene);
}

Test(scene_set_player_next_skin, basic_next_skin)
{
    scene_t *scene = scene_create(SCENE_GAME);

    scene_set_player_next_skin(scene);
    cr_assert_eq(scene->game->player->skin.current_skin, SKIN_GIRL);
    scene_set_player_next_skin(scene);
    cr_assert_eq(scene->game->player->skin.current_skin, SKIN_BOY);
    scene_destroy(scene);
}

Test(scene_set_player_next_skin, next_skin_without_game)
{
    scene_t *scene = scene_create(SCENE_MENU);

    scene_set_player_next_skin(scene);
    cr_assert(scene->game == NULL);
    scene_destroy(scene);
}

Test(scene_set_player_next_skin, next_skin_on_null)
{
    scene_set_player_next_skin(NULL);
}

Test(event_func_switch_skin, basic_switch_skin)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = NULL;

    scene_manager_set_scene(scene_manager, SCENE_GAME);
    scene = scene_manager_get_current(scene_manager);
    cr_assert(event_func_switch_skin(scene_manager, scene, engine) == OK);
    cr_assert_eq(scene->game->player->skin.current_skin, SKIN_GIRL);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}

Test(event_func_switch_skin, switch_skin_on_null)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));
    scene_manager_t *scene_manager = scene_manager_create();
    scene_t *scene = scene_manager_get_current(scene_manager);

    cr_assert(event_func_switch_skin(NULL, scene, engine) == ERROR);
    cr_assert(event_func_switch_skin(scene_manager, NULL, engine) == ERROR);
    cr_assert(event_func_switch_skin(scene_manager, scene, NULL) == ERROR);
    scene_manager_destroy(scene_manager);
    engine_destroy(engine);
}
