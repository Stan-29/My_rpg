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
    if (!scene || !scene->player)
        return;
    player_update_dir(scene->player, dir);
}

void scene_update(scene_t *scene, float dt)
{
    sfVector2f prev_pos = {0};
    sfVector2f pos = {0};
    sfVector2f dir = {0};

    if (!scene || !scene->map || !scene->player)
        return;
    prev_pos = player_get_pos(scene->player);
    player_update(scene->player, scene->map, dt);
    pos = player_get_pos(scene->player);
    dir = player_get_movement(scene->player);
    map_update_view(scene->map, &pos, &dir, dt);
    if (prev_pos.x != pos.x || prev_pos.y != pos.y)
        scene_play_sound(scene,
            map_get_floor_sound(scene->map, &pos));
    if (map_teleport(scene->map, &pos)) {
        player_update_pos(scene->player, &pos);
        map_set_center(scene->map, &pos);
        scene_play_sound(scene, SOUND_TP);
    }
    player_reset_inputs(scene->player);
}

void scene_set_player_run(scene_t *scene)
{
    if (!scene || !scene->player)
        return;
    player_set_run(scene->player);
}

void scene_set_player_attack(scene_t *scene)
{
    if (!scene || !scene->player)
        return;
    player_set_attack(scene->player);
}
