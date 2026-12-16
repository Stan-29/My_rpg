/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_checks
*/
#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep
#include "maths/maths.h"

#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Graphics/View.h>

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

static sfFloatRect get_camera_rect(sfView *camera)
{
    sfVector2f center = {0};
    sfVector2f size = {0};
    sfFloatRect borders = {0};

    center = sfView_getCenter(camera);
    size = sfView_getSize(camera);
    borders.left = center.x - size.x / 2;
    borders.width = size.x;
    borders.top = center.y - size.y / 2;
    borders.height = size.y;
    return borders;
}

static void clamp_tile(sfVector2i *tile, const single_map_t *current_map)
{
    tile->x = clamp_value(tile->x, 0, current_map->nb_col - 1);
    tile->y = clamp_value(tile->y, 0, current_map->nb_row - 1);
}

static void add_view_margins(tile_range_t *tile_range)
{
    tile_range->first.x -= VIEW_MARGIN_COLS;
    tile_range->first.y -= VIEW_MARGIN_TOP_ROWS;
    tile_range->last.x += VIEW_MARGIN_COLS;
    tile_range->last.y += VIEW_MARGIN_BOTTOM_ROWS;
}

tile_range_t map_get_view_borders(map_t *map)
{
    tile_range_t tile_range = {0};
    sfFloatRect borders = {0};
    sfVector2f bottom_right = {0};

    if (!map)
        return tile_range;
    borders = get_camera_rect(map->camera);
    bottom_right.x = borders.left + borders.width;
    bottom_right.y = borders.top + borders.height;
    tile_range.first = map_tile_from_world(
        &(sfVector2f){borders.left, borders.top});
    tile_range.last = map_tile_from_world(&bottom_right);
    add_view_margins(&tile_range);
    clamp_tile(&tile_range.first, &map->maps[map->current_map]);
    clamp_tile(&tile_range.last, &map->maps[map->current_map]);
    return tile_range;
}
