/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_mini_map
*/
#include "defines.h"

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/CircleShape.h>
#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/PrimitiveType.h>
#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Types.h>
#include <SFML/Graphics/Vertex.h>
#include <SFML/Graphics/VertexArray.h>
#include <SFML/Graphics/View.h>
#include <SFML/System/Vector2.h>

#include <stddef.h>

static unsigned int create_view(single_map_t *map)
{
    sfFloatRect rect = {0};
    sfFloatRect viewport =
    {MINI_MAP_X, MINI_MAP_Y, MINI_MAP_W, MINI_MAP_H};

    rect.left = MAP_OFFSET_X - (map->nb_row * HALF_TILE_W);
    rect.top = MAP_OFFSET_Y;
    rect.width = (map->nb_col + map->nb_row) * HALF_TILE_W;
    rect.height = (map->nb_col + map->nb_row) * HALF_TILE_H;
    map->mini_map_view = sfView_createFromRect(rect);
    if (!map->mini_map_view)
        return ERROR;
    sfView_setViewport(map->mini_map_view, viewport);
    return OK;
}

static void add_point(sfVertexArray *tiles, float x, float y,
    const sfColor *color)
{
    sfVertex pixel = {{x, y}, *color, {0, 0}};

    sfVertexArray_append(tiles, pixel);
}

static void add_tile(single_map_t *map, int row, int col)
{
    floor_id_t floor_id = map->map_floors[row][col];
    sfColor floor_color = floor_tab[floor_id].color;
    float x = TILE_TO_WORLD_X(col, row);
    float y = TILE_TO_WORLD_Y(col, row);

    add_point(map->mini_map_tiles, x, y, &floor_color);
    add_point(map->mini_map_tiles, x + HALF_TILE_W, y + HALF_TILE_H,
        &floor_color);
    add_point(map->mini_map_tiles, x, y + TILE_H, &floor_color);
    add_point(map->mini_map_tiles, x - HALF_TILE_W, y + HALF_TILE_H,
        &floor_color);
}

static unsigned int create_tiles(single_map_t *map)
{
    map->mini_map_tiles = sfVertexArray_create();
    if (!map->mini_map_tiles)
        return ERROR;
    sfVertexArray_setPrimitiveType(map->mini_map_tiles, sfQuads);
    for (unsigned int row = 0; row < map->nb_row; row++)
        for (unsigned int col = 0; col < map->nb_col; col++)
            add_tile(map, row, col);
    return OK;
}

unsigned int mini_map_create(single_map_t *map)
{
    if (create_view(map) == ERROR)
        return ERROR;
    return create_tiles(map);
}

sfCircleShape *mini_map_create_player(void)
{
    sfCircleShape *shape = sfCircleShape_create();

    if (!shape)
        return NULL;
    sfCircleShape_setRadius(shape, MINI_MAP_PLAYER_RADIUS);
    sfCircleShape_setOrigin(shape,
        (sfVector2f){MINI_MAP_PLAYER_RADIUS, MINI_MAP_PLAYER_RADIUS});
    sfCircleShape_setFillColor(shape, sfRed);
    return shape;
}

void mini_map_destroy(single_map_t *map)
{
    if (map->mini_map_tiles)
        sfVertexArray_destroy(map->mini_map_tiles);
    if (map->mini_map_view)
        sfView_destroy(map->mini_map_view);
}

void map_draw_mini_map(map_t *map, sfRenderWindow *window,
    const sfVector2f *pos)
{
    single_map_t *current_map = NULL;

    if (!map || !window || !pos)
        return;
    current_map = &map->maps[map->current_map];
    sfRenderWindow_setView(window, current_map->mini_map_view);
    sfRenderWindow_drawVertexArray(window, current_map->mini_map_tiles, NULL);
    sfCircleShape_setPosition(map->player_shape, *pos);
    sfRenderWindow_drawCircleShape(window, map->player_shape, NULL);
}
