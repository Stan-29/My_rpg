/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_save_scene
*/
#include <criterion/criterion.h>

#include "defines.h"
#include "types.h"

#include "map/map.h"
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep
#include "save/save.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep

#include <stdio.h>
#include <unistd.h>

Test(scene_load_save, load_on_invalid_params)
{
    scene_t *menu = scene_create(SCENE_MENU);
    scene_t *game = scene_create(SCENE_GAME);

    cr_assert(scene_load_save(NULL, 0) == ERROR);
    cr_assert(scene_load_save(menu, 0) == ERROR);
    cr_assert(scene_load_save(game, SAVE_COUNT) == ERROR);
    scene_destroy(menu);
    scene_destroy(game);
}

Test(scene_load_save, map_none_uses_default_map)
{
    scene_t *scene = scene_create(SCENE_GAME);
    FILE *file = fopen("./saves/tests_load_none.data", "w");

    fprintf(file, "Map : 0\n");
    fclose(file);
    save_path_tab[0] = "./saves/tests_load_none.data";
    cr_assert(scene_load_save(scene, 0) == OK);
    unlink(save_path_tab[0]);
    cr_assert_eq(map_get_current(scene->game->map), default_save.map);
    cr_assert_eq(scene->game->save_slot, 0);
    scene_destroy(scene);
}

Test(scene_load_save, unknown_map_uses_default_map)
{
    scene_t *scene = scene_create(SCENE_GAME);
    FILE *file = fopen("./saves/tests_load_map.data", "w");

    fprintf(file, "Map : 99\n");
    fclose(file);
    save_path_tab[0] = "./saves/tests_load_map.data";
    cr_assert(scene_load_save(scene, 0) == OK);
    unlink(save_path_tab[0]);
    cr_assert_eq(map_get_current(scene->game->map), default_save.map);
    scene_destroy(scene);
}

Test(scene_load_save, colliding_pos_uses_default_pos)
{
    scene_t *scene = scene_create(SCENE_GAME);
    FILE *file = fopen("./saves/tests_load_pos.data", "w");

    fprintf(file, "Pos x : -100000\nPos y : -100000\n");
    fclose(file);
    save_path_tab[1] = "./saves/tests_load_pos.data";
    cr_assert(scene_load_save(scene, 1) == OK);
    unlink(save_path_tab[1]);
    cr_assert_float_eq(player_get_pos(scene->game->player).x,
        default_save.player.pos.x, 0.01);
    cr_assert_float_eq(player_get_pos(scene->game->player).y,
        default_save.player.pos.y, 0.01);
    scene_destroy(scene);
}

Test(scene_load_save, basic_load)
{
    scene_t *scene = scene_create(SCENE_GAME);
    FILE *file = fopen("./saves/tests_load_ok.data", "w");

    fprintf(file, "Hp : 42\nAttack : 20\n");
    fclose(file);
    save_path_tab[2] = "./saves/tests_load_ok.data";
    cr_assert(scene_load_save(scene, 2) == OK);
    unlink(save_path_tab[2]);
    cr_assert_eq(scene->game->save_slot, 2);
    cr_assert_eq(player_get_stat(scene->game->player, STAT_HP), 42);
    cr_assert_eq(player_get_stat(scene->game->player, STAT_ATTACK), 20);
    scene_destroy(scene);
}

Test(scene_load_save, progress_skin_and_coins_round_trip)
{
    scene_t *saved = scene_create(SCENE_GAME);
    scene_t *loaded = scene_create(SCENE_GAME);

    save_path_tab[2] = "./saves/tests_round_trip.data";
    saved->game->save_slot = 2;
    saved->game->progress.chapter = 4;
    saved->game->progress.play_time = 125;
    saved->game->player->inventory.coins = 77;
    player_set_skin(saved->game->player, SKIN_GIRL);
    cr_assert(scene_save(saved) == OK);
    loaded->game->play_timer = 0.5f;
    cr_assert(scene_load_save(loaded, 2) == OK);
    unlink(save_path_tab[2]);
    cr_assert_eq(loaded->game->progress.chapter, 4);
    cr_assert_eq(loaded->game->progress.play_time, 125);
    cr_assert_float_eq(loaded->game->play_timer, 0, 0.001);
    cr_assert_eq(loaded->game->player->inventory.coins, 77);
    cr_assert_eq(loaded->game->player->skin.current_skin, SKIN_GIRL);
    scene_destroy(saved);
    scene_destroy(loaded);
}

Test(scene_save, save_on_invalid_params)
{
    scene_t *menu = scene_create(SCENE_MENU);

    cr_assert(scene_save(NULL) == ERROR);
    cr_assert(scene_save(menu) == ERROR);
    scene_destroy(menu);
}

Test(scene_save, no_loaded_slot)
{
    scene_t *scene = scene_create(SCENE_GAME);

    cr_assert_eq(scene->game->save_slot, SAVE_COUNT);
    cr_assert(scene_save(scene) == OK);
    scene_destroy(scene);
}

Test(scene_save, basic_save)
{
    scene_t *scene = scene_create(SCENE_GAME);
    char *buffer = NULL;

    save_path_tab[1] = "./saves/tests_save_ok.data";
    scene->game->save_slot = 1;
    cr_assert(scene_save(scene) == OK);
    buffer = save_read_file(save_path_tab[1]);
    unlink(save_path_tab[1]);
    cr_assert(save_find_line(buffer, "Map") != NULL);
    cr_assert(save_find_line(buffer, "Hp") != NULL);
    scene_destroy(scene);
}
