/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_save
*/
#include "defines.h"
#include "garbage_collector/garbage_collector.h"
#include "map/map.h"
#include "player/player.h"
#include "save/save.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep

#include <stddef.h>

static void scene_fix_save_position(scene_game_t *game, save_t *save)
{
    if (save->map == MAP_NONE || save->map >= MAP_COUNT)
        save->map = default_save.map;
    map_set_current(game->map, save->map);
    if (map_collides(game->map, &save->player.pos))
        save->player.pos = default_save.player.pos;
}

unsigned int scene_load_save(scene_t *scene, unsigned int slot)
{
    save_t save = {0};
    char *buffer = NULL;

    if (!scene || !scene->game || slot >= SAVE_COUNT)
        return ERROR;
    scene->game->save_slot = slot;
    scene->game->play_timer = 0;
    buffer = save_read_file(save_path_tab[slot]);
    save_load(&save, buffer);
    if (buffer != NULL)
        garbage_collector_free(buffer);
    scene_fix_save_position(scene->game, &save);
    player_load_save(scene->game->player, &save.player);
    scene->game->progress = save.progress;
    map_set_center(scene->game->map, &save.player.pos);
    return OK;
}

unsigned int scene_save(scene_t *scene)
{
    save_t save = {0};

    if (!scene || !scene->game)
        return ERROR;
    if (scene->game->save_slot >= SAVE_COUNT)
        return OK;
    player_fill_save(scene->game->player, &save.player);
    save.map = map_get_current(scene->game->map);
    save.progress = scene->game->progress;
    return save_write(scene->game->save_slot, &save);
}
