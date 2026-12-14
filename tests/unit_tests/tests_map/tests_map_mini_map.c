/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_mini_map
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/CircleShape.h>
#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/VertexArray.h>
#include <SFML/Graphics/View.h>
#include <SFML/System/Vector2.h>

#include <stddef.h>

Test(mini_map_create, basic_create)
{
    map_t *map = map_create();

    cr_assert(map->maps[MAP_BEACH].mini_map_view != NULL);
    cr_assert(map->maps[MAP_BEACH].mini_map_tiles != NULL);
    map_destroy(map);
}

Test(mini_map_create, four_points_per_tile)
{
    map_t *map = map_create();
    single_map_t *beach = &map->maps[MAP_BEACH];

    cr_assert_eq(sfVertexArray_getVertexCount(beach->mini_map_tiles),
        beach->nb_row * beach->nb_col * 4);
    map_destroy(map);
}

Test(mini_map_create, left_point_of_first_tile)
{
    map_t *map = map_create();
    sfVertex *point = sfVertexArray_getVertex(
        map->maps[MAP_BEACH].mini_map_tiles, 3);

    cr_assert_float_eq(point->position.x, MAP_OFFSET_X - HALF_TILE_W, 0.01);
    cr_assert_float_eq(point->position.y, MAP_OFFSET_Y + HALF_TILE_H, 0.01);
    map_destroy(map);
}

Test(mini_map_create, first_tile_of_second_row)
{
    map_t *map = map_create();
    single_map_t *beach = &map->maps[MAP_BEACH];
    sfVertex *point = sfVertexArray_getVertex(beach->mini_map_tiles,
        beach->nb_col * 4);

    cr_assert_float_eq(point->position.x, MAP_OFFSET_X + HALF_TILE_W, 0.01);
    cr_assert_float_eq(point->position.y, MAP_OFFSET_Y + HALF_TILE_H, 0.01);
    map_destroy(map);
}

Test(mini_map_create, view_cuts_saw_teeth)
{
    map_t *map = map_create();
    sfView *view = map->maps[MAP_BEACH].mini_map_view;

    cr_assert_float_eq(sfView_getSize(view).x, 9888, 0.01);
    cr_assert_float_eq(sfView_getSize(view).y, 4896, 0.01);
    map_destroy(map);
}

Test(mini_map_create, view_starts_at_map_offset)
{
    map_t *map = map_create();
    sfView *view = map->maps[MAP_BEACH].mini_map_view;

    cr_assert_float_eq(sfView_getCenter(view).x, 4944, 0.01);
    cr_assert_float_eq(sfView_getCenter(view).y, 2596, 0.01);
    map_destroy(map);
}

Test(mini_map_create, viewport_position)
{
    map_t *map = map_create();
    sfFloatRect viewport = sfView_getViewport(
        map->maps[MAP_BEACH].mini_map_view);

    cr_assert_float_eq(viewport.left, MINI_MAP_X, 0.01);
    cr_assert_float_eq(viewport.top, MINI_MAP_Y, 0.01);
    map_destroy(map);
}

Test(mini_map_create_player, basic_create_player)
{
    sfCircleShape *shape = mini_map_create_player();

    cr_assert(shape != NULL);
    cr_assert_float_eq(sfCircleShape_getRadius(shape),
        MINI_MAP_PLAYER_RADIUS, 0.01);
    sfCircleShape_destroy(shape);
}

Test(mini_map_destroy, destroy_empty_map)
{
    single_map_t map = {0};

    mini_map_destroy(&map);
}

Test(map_draw_mini_map, draw_mini_map_null_window)
{
    map_t *map = map_create();

    map_draw_mini_map(map, NULL, &(sfVector2f){0, 0});
    cr_assert(map != NULL);
    map_destroy(map);
}

Test(map_draw_mini_map, draw_mini_map_null_map)
{
    map_draw_mini_map(NULL, NULL, NULL);
}
