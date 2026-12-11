/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_save
*/
#include "garbage_collector/garbage_collector.h"
#include "map/map.h"
#include "player/player.h"
#include "save/save.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep

#include <stddef.h>

void scene_load_save(scene_t *scene, unsigned int slot)
{
    save_t save = {0};
    char *buffer = NULL;

    if (!scene || !scene->game || slot >= SAVE_COUNT)
        return;
    scene->game->save_slot = slot;
    buffer = save_read_file(save_path_tab[slot]);
    save_load(&save, buffer);
    garbage_collector_free(buffer);
    player_load_save(scene->game->player, &save.player);
    map_set_current(scene->game->map, save.map);
    map_set_center(scene->game->map, &save.player.pos);
}

void scene_save(scene_t *scene)
{
    save_t save = {0};

    if (!scene || !scene->game || scene->game->save_slot >= SAVE_COUNT)
        return;
    player_fill_save(scene->game->player, &save.player);
    save.map = map_get_current(scene->game->map);
    save_write(scene->game->save_slot, &save);
}
