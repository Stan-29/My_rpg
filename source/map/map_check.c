/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_checks
*/
#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/View.h>
#include <SFML/System/Vector2.h>

#include <stddef.h>
#include <math.h>

sfVector2i get_tab_pos_from_screen(const sfVector2f *pos)
{
    sfVector2i tile = {-1, -1};
    float a = 0;
    float b = 0;
    int u = 0;
    int v = 0;

    if (!pos)
        return tile;
    a = (pos->x - MAP_OFFSET_X) / HALF_TILE_W;
    b = (pos->y - MAP_OFFSET_Y) / HALF_TILE_H;
    u = (int)floorf((a + b) / 2.0f);
    v = (int)floorf((b - a) / 2.0f);
    tile.x = (int)floorf((u - v) / 2.0f);
    tile.y = u + v;
    return tile;
}

bool map_collides(map_t *map, const sfVector2f *feet_pos)
{
    sfVector2i tile = {0};
    single_map_t *current_map = NULL;

    if (!map || !feet_pos)
        return true;
    tile = get_tab_pos_from_screen(feet_pos);
    current_map = &map->maps[map->current_map];
    if (tile.x < 0 || tile.x >= (int)current_map->nb_col ||
        tile.y < 0 || tile.y >= (int)current_map->nb_row)
        return true;
    if (object_tab[current_map->map_objects[tile.y][tile.x]].solid == true ||
        floor_tab[current_map->map_floors[tile.y][tile.x]].walkable == false)
        return true;
    return false;
}
