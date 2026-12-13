/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_update
*/
#include "types.h"

#include "map/map.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "player/player.h"

void scene_update_player_dir(scene_t *scene, sfVector2f *dir)
{
    if (!scene || !scene->game)
        return;
    player_update_dir(scene->game->player, dir);
}

static void scene_check_teleport(scene_t *scene, sfVector2f *pos)
{
    if (!map_teleport(scene->game->map, pos))
        return;
    player_update_pos(scene->game->player, pos);
    map_set_center(scene->game->map, pos);
    scene_play_sound(scene, SOUND_TP);
}

void scene_update(scene_t *scene, float dt)
{
    sfVector2f prev_pos = {0};
    sfVector2f pos = {0};
    sfVector2f dir = {0};

    if (!scene || !scene->game)
        return;
    prev_pos = player_get_pos(scene->game->player);
    player_update(scene->game->player, scene->game->map, dt);
    pos = player_get_pos(scene->game->player);
    dir = player_get_movement(scene->game->player);
    map_update_view(scene->game->map, &pos, &dir, dt);
    if (prev_pos.x != pos.x || prev_pos.y != pos.y)
        scene_play_sound(scene,
            map_get_floor_sound(scene->game->map, &pos));
    scene_check_teleport(scene, &pos);
    scene_game_update_time(scene->game, dt);
    player_reset_inputs(scene->game->player);
}

void scene_set_player_run(scene_t *scene)
{
    if (!scene || !scene->game)
        return;
    player_set_run(scene->game->player);
}

void scene_set_player_attack(scene_t *scene)
{
    if (!scene || !scene->game)
        return;
    player_set_attack(scene->game->player);
}

void scene_set_player_next_skin(scene_t *scene)
{
    if (!scene || !scene->game)
        return;
    player_set_next_skin(scene->game->player);
}
