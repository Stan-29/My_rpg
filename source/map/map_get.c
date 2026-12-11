/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_checks
*/
#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>

#include <stddef.h>

float map_get_floor_speed(map_t *map, const sfVector2f *player_pos)
{
    float speed = 0;
    single_map_t *current_map = NULL;
    sfVector2i tile = {0};
    floor_id_t floor_id = 0;

    if (!map || !player_pos)
        return 0;
    current_map = &map->maps[map->current_map];
    tile = get_tab_pos_from_screen(player_pos);
    if (tile.x < 0 || tile.x >= (int)current_map->nb_col ||
        tile.y < 0 || tile.y >= (int)current_map->nb_row)
        return 0;
    floor_id = current_map->map_floors[tile.y][tile.x];
    speed = floor_tab[floor_id].speed_modifier;
    return speed;
}

sound_id_t map_get_floor_sound(map_t *map, const sfVector2f *player_pos)
{
    sound_id_t sound_id = 0;
    single_map_t *current_map = NULL;
    sfVector2i tile = {0};
    floor_id_t floor_id = 0;

    if (!map || !player_pos)
        return 0;
    current_map = &map->maps[map->current_map];
    tile = get_tab_pos_from_screen(player_pos);
    if (tile.x < 0 || tile.x >= (int)current_map->nb_col ||
        tile.y < 0 || tile.y >= (int)current_map->nb_row)
        return SOUND_NONE;
    floor_id = current_map->map_floors[tile.y][tile.x];
    sound_id = floor_tab[floor_id].sound_id;
    return sound_id;
}

unsigned int map_get_current(map_t *map)
{
    if (!map)
        return MAP_NONE;
    return map->current_map;
}
