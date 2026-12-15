/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_scene_update
*/
#include <criterion/criterion.h>

#include "types.h"

#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "player/player_internal.h" // IWYU pragma: keep
#include "map/map_internal.h" // IWYU pragma: keep
#include "sound/sound_internal.h" // IWYU pragma: keep
#include "linked_list/linked_list.h"
#include "save/save.h"

Test(scene_update_player_dir, basic_update_player_dir)
{
    scene_t *scene = scene_create(SCENE_GAME);

    scene_update_player_dir(scene, &(sfVector2f){0, 1});
    cr_assert_float_eq(scene->game->player->move.movement.y, 1, 0.01);
    scene_destroy(scene);
}

Test(scene_update_player_dir, update_player_dir_without_player)
{
    scene_t *scene = scene_create(SCENE_MENU);

    scene_update_player_dir(scene, &(sfVector2f){0, 1});
    cr_assert(scene->game == NULL);
    scene_destroy(scene);
}

Test(scene_update_player_dir, update_player_dir_on_null)
{
    scene_update_player_dir(NULL, &(sfVector2f){0, 1});
}

Test(scene_update, player_moves_and_inputs_reset)
{
    scene_t *scene = scene_create(SCENE_GAME);
    sfVector2f start = scene->game->player->move.pos;

    scene_update_player_dir(scene, &(sfVector2f){0, 1});
    scene_update(scene, 1);
    cr_assert(scene->game->player->move.pos.y > start.y);
    cr_assert_float_eq(scene->game->player->move.movement.y, 0, 0.01);
    scene_destroy(scene);
}

Test(scene_update, update_without_map)
{
    scene_t *scene = scene_create(SCENE_MENU);

    scene_update(scene, 1);
    cr_assert(scene->game == NULL);
    scene_destroy(scene);
}

Test(scene_update, moving_on_grass_plays_grass_step)
{
    scene_t *scene = scene_create(SCENE_GAME);
    sound_t *grass_step = linked_list_get_data(
        linked_list_get_next(scene->lists->ll_sounds));

    scene->game->map->maps[scene->game->map->current_map].map_floors
        [PLAYER_SPAWN_ROW][PLAYER_SPAWN_COL] = FLOOR_GRASS;
    scene_update_player_dir(scene, &(sfVector2f){0, 1});
    scene_update(scene, 0.01f);
    cr_assert(sound_get_id(grass_step) == SOUND_STEP_GRASS);
    cr_assert(sfSound_getStatus(grass_step->sound) == sfPlaying);
    scene_destroy(scene);
}

Test(scene_update, idle_plays_no_step)
{
    scene_t *scene = scene_create(SCENE_GAME);
    sound_t *grass_step = linked_list_get_data(
        linked_list_get_next(scene->lists->ll_sounds));

    scene->game->map->maps[scene->game->map->current_map].map_floors
        [PLAYER_SPAWN_ROW][PLAYER_SPAWN_COL] = FLOOR_GRASS;
    scene_update(scene, 0.01f);
    cr_assert(sfSound_getStatus(grass_step->sound) != sfPlaying);
    scene_destroy(scene);
}

Test(scene_update, update_on_null)
{
    scene_update(NULL, 1);
}

Test(scene_set_player_run, set_run_without_player)
{
    scene_t *scene = scene_create(SCENE_MENU);

    scene_set_player_run(scene);
    cr_assert(scene->game == NULL);
    scene_destroy(scene);
}

Test(scene_set_player_run, set_run_on_null)
{
    scene_set_player_run(NULL);
}

Test(scene_set_player_attack, set_attack_on_null)
{
    scene_set_player_attack(NULL);
}
