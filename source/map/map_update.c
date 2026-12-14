/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_update
*/
#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/View.h>
#include <SFML/System/Vector2.h>

static float clamp_axis(float value, float start, float length, float view)
{
    float half = view / 2.0f;

    if (length <= view)
        return start + length / 2.0f;
    if (value < start + half)
        return start + half;
    if (value > start + length - half)
        return start + length - half;
    return value;
}

static void clamp_center(map_t *map, sfVector2f *center)
{
    single_map_t *current = &map->maps[map->current_map];
    sfVector2f size = sfView_getSize(map->camera);
    float left = MAP_OFFSET_X - current->nb_row * HALF_TILE_W;
    float span = current->nb_col + current->nb_row;

    center->x = clamp_axis(center->x, left, span * HALF_TILE_W, size.x);
    center->y = clamp_axis(center->y, MAP_OFFSET_Y,
        span * HALF_TILE_H, size.y);
}

void map_update_view(map_t *map, const sfVector2f *pos, sfVector2f *dir,
    float dt)
{
    sfVector2f target = {0};
    float factor = CAMERA_SMOOTH * dt;
    sfVector2f center = {0};

    if (!map || !pos || !dir)
        return;
    if (factor > 1)
        factor = 1;
    target.x = pos->x + dir->x * CAMERA_LOOKAHEAD;
    target.y = pos->y + dir->y * CAMERA_LOOKAHEAD;
    center = sfView_getCenter(map->camera);
    center.x = center.x + (target.x - center.x) * factor;
    center.y = center.y + (target.y - center.y) * factor;
    clamp_center(map, &center);
    sfView_setCenter(map->camera, center);
}

void map_set_center(map_t *map, const sfVector2f *pos)
{
    if (!map || !pos)
        return;
    sfView_setCenter(map->camera, *pos);
}

void map_set_current(map_t *map, unsigned int map_id)
{
    if (!map || map_id == MAP_NONE || map_id >= MAP_COUNT)
        return;
    map->current_map = map_id;
}

static int map_get_tp_id(map_t *map, const sfVector2f *feet_pos)
{
    sfVector2i tile = get_tab_pos_from_screen(feet_pos);

    for (unsigned int id = 0; tp_infos[id].original_map != MAP_NONE; id++) {
        if (tp_infos[id].original_map != map->current_map)
            continue;
        if (tp_infos[id].original_pos.x == tile.x &&
            tp_infos[id].original_pos.y == tile.y)
            return id;
    }
    return -1;
}

bool map_teleport(map_t *map, sfVector2f *feet_pos)
{
    int tp_id = -1;
    sfVector2i tile = {0};

    if (!map || !feet_pos)
        return false;
    tp_id = map_get_tp_id(map, feet_pos);
    if (tp_id == -1)
        return false;
    map_set_current(map, tp_infos[tp_id].new_map);
    tile = tp_infos[tp_id].new_pos;
    feet_pos->x = TILE_TO_WORLD_X(tile.x, tile.y);
    feet_pos->y = TILE_TO_WORLD_Y(tile.x, tile.y) + HALF_TILE_H;
    return true;
}
