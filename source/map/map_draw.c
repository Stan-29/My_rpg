/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_draw
*/
#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/System/Vector2.h>

static void map_draw_floor_tile(map_t *map, sfRenderWindow *window,
    int row, int col)
{
    single_map_t *current_map = &map->maps[map->current_map];
    sfTexture *texture = map->floor_textures[current_map->map_floors[row][col]];
    sfVector2u size = sfTexture_getSize(texture);
    float scale = (float)TILE_W / size.x;
    sfVector2f pos = {TILE_TO_WORLD_X(col, row), TILE_TO_WORLD_Y(col, row)};

    sfSprite_setTexture(map->sprite, texture, sfTrue);
    sfSprite_setScale(map->sprite, (sfVector2f){scale, scale});
    sfSprite_setOrigin(map->sprite, (sfVector2f){size.x / 2.0f, 0});
    sfSprite_setPosition(map->sprite, pos);
    sfRenderWindow_drawSprite(window, map->sprite, NULL);
}

void map_draw_floor(map_t *map, sfRenderWindow *window)
{
    tile_range_t range = {0};

    if (map == NULL || window == NULL)
        return;
    sfRenderWindow_setView(window, map->camera);
    range = map_get_view_borders(map);
    for (int row = range.first.y; row <= range.last.y; row++)
        for (int col = range.first.x; col <= range.last.x; col++)
            map_draw_floor_tile(map, window, row, col);
}

static sfVector2f map_get_object_base(int col, int row)
{
    sfVector2f pos = {TILE_TO_WORLD_X(col, row), TILE_TO_WORLD_Y(col, row)};

    pos.y += OBJECT_BASE_Y;
    return pos;
}

static void map_draw_object(map_t *map, sfRenderWindow *window,
    int row, int col)
{
    single_map_t *current_map = &map->maps[map->current_map];
    int id = current_map->map_objects[row][col];
    sfTexture *texture = NULL;
    sfVector2u size = {0};
    sfVector2f pos = map_get_object_base(col, row);
    float scale = 0;

    if (id == OBJECT_NONE)
        return;
    texture = map->object_textures[id];
    size = sfTexture_getSize(texture);
    scale = (float)TILE_W / size.x;
    sfSprite_setTexture(map->sprite, texture, sfTrue);
    sfSprite_setScale(map->sprite, (sfVector2f){scale, scale});
    sfSprite_setOrigin(map->sprite, (sfVector2f){size.x / 2.0f, size.y});
    sfSprite_setPosition(map->sprite, pos);
    sfRenderWindow_drawSprite(window, map->sprite, NULL);
}

static void update_object_range(tile_range_t *range, float feet_y,
    bool front)
{
    if (front) {
        while (range->first.y <= range->last.y &&
            map_get_object_base(0, range->first.y).y < feet_y)
            range->first.y++;
    } else {
        while (range->last.y >= range->first.y &&
            map_get_object_base(0, range->last.y).y >= feet_y)
            range->last.y--;
    }
}

void map_draw_objects(map_t *map, sfRenderWindow *window,
    float feet_y, bool front)
{
    tile_range_t range = {0};

    if (map == NULL || window == NULL)
        return;
    range = map_get_view_borders(map);
    update_object_range(&range, feet_y, front);
    for (int row = range.first.y; row <= range.last.y; row++)
        for (int col = range.first.x; col <= range.last.x; col++)
            map_draw_object(map, window, row, col);
}
