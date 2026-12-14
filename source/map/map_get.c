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

int map_get_floor_id(map_t *map, const sfVector2f *player_pos)
{
    single_map_t *current_map = NULL;
    sfVector2i tile = {0};

    if (!map || !player_pos)
        return -1;
    current_map = &map->maps[map->current_map];
    tile = map_tile_from_world(player_pos);
    if (tile.x < 0 || tile.x >= (int)current_map->nb_col ||
        tile.y < 0 || tile.y >= (int)current_map->nb_row)
        return -1;
    return current_map->map_floors[tile.y][tile.x];
}

float map_get_floor_speed(map_t *map, const sfVector2f *player_pos)
{
    int floor_id = map_get_floor_id(map, player_pos);

    if (floor_id == -1)
        return 0;
    return floor_tab[floor_id].speed_modifier;
}

sound_id_t map_get_floor_sound(map_t *map, const sfVector2f *player_pos)
{
    int floor_id = map_get_floor_id(map, player_pos);

    if (floor_id == -1)
        return SOUND_NONE;
    return floor_tab[floor_id].sound_id;
}

map_id_t map_get_current(map_t *map)
{
    if (!map)
        return MAP_NONE;
    return map->current_map;
}
