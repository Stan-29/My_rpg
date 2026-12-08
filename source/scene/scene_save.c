/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_save
*/
#include "garbage_collector/garbage_collector.h"
#include "player/player.h"
#include "save/save.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep

#include <stddef.h>

void scene_load_save(scene_t *scene, unsigned int slot)
{
    int stats[STAT_COUNT] = {0};
    char *buffer = NULL;

    if (!scene || !scene->player || slot >= SAVE_COUNT)
        return;
    scene->save_slot = slot;
    buffer = save_read_file(save_path_tab[slot]);
    save_load_stats(stats, buffer);
    player_set_stats(scene->player, stats);
    garbage_collector_free(buffer);
}

void scene_save(scene_t *scene)
{
    if (!scene || !scene->player)
        return;
    save_write(scene->save_slot, scene->player);
}
