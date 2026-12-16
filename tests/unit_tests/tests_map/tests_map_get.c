/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_get
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>

Test(map_get_floor_speed, sand_speed)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_SAND;
    cr_assert_float_eq(map_get_floor_speed(map, &pos), 0.75f, 0.001);
    map_destroy(map);
}

Test(map_get_floor_speed, cobble_speed)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_COBBLE;
    cr_assert_float_eq(map_get_floor_speed(map, &pos), 1.2f, 0.001);
    map_destroy(map);
}

Test(map_get_floor_speed, outside_map)
{
    map_t *map = map_create();

    cr_assert_float_eq(map_get_floor_speed(map, &(sfVector2f){-5000, -5000}),
        0, 0.001);
    map_destroy(map);
}

Test(map_get_floor_speed, not_square_map_uses_row_then_col)
{
    map_t *map = map_create();
    single_map_t *beach = &map->maps[MAP_BEACH];
    sfVector2f pos = {TILE_TO_WORLD_X(15, 5),
        TILE_TO_WORLD_Y(15, 5) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    beach->map_floors[5][15] = FLOOR_COBBLE;
    beach->nb_row = 10;
    beach->nb_col = 20;
    cr_assert_float_eq(map_get_floor_speed(map, &pos), 1.2f, 0.001);
    map_destroy(map);
}

Test(map_get_floor_sound, sand_sound)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_SAND;
    cr_assert_eq(map_get_floor_sound(map, &pos), SOUND_STEP_SAND);
    map_destroy(map);
}

Test(map_get_floor_sound, water_has_no_sound)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_WATER;
    cr_assert_eq(map_get_floor_sound(map, &pos), SOUND_NONE);
    map_destroy(map);
}

Test(map_get_floor_sound, outside_map)
{
    map_t *map = map_create();

    cr_assert_eq(map_get_floor_sound(map, &(sfVector2f){-5000, -5000}),
        SOUND_NONE);
    map_destroy(map);
}

Test(map_get_floor_speed, null_params)
{
    map_t *map = map_create();

    cr_assert_float_eq(map_get_floor_speed(NULL, &(sfVector2f){0, 0}),
        0, 0.01);
    cr_assert_float_eq(map_get_floor_speed(map, NULL), 0, 0.01);
    map_destroy(map);
}

Test(map_get_floor_sound, null_params)
{
    map_t *map = map_create();

    cr_assert_eq(map_get_floor_sound(NULL, &(sfVector2f){0, 0}), 0);
    cr_assert_eq(map_get_floor_sound(map, NULL), 0);
    map_destroy(map);
}

Test(map_get_floor_id, basic_get_floor_id)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_COBBLE;
    cr_assert_eq(map_get_floor_id(map, &pos), FLOOR_COBBLE);
    map_destroy(map);
}

Test(map_get_floor_id, get_floor_id_on_null)
{
    map_t *map = map_create();

    cr_assert_eq(map_get_floor_id(NULL, &(sfVector2f){0, 0}), -1);
    cr_assert_eq(map_get_floor_id(map, NULL), -1);
    map_destroy(map);
}

Test(map_get_floor_id, outside_map)
{
    map_t *map = map_create();

    cr_assert_eq(map_get_floor_id(map, &(sfVector2f){-5000, -5000}), -1);
    map_destroy(map);
}

Test(map_get_current, null_map)
{
    cr_assert_eq(map_get_current(NULL), MAP_NONE);
}

Test(map_get_view_borders, view_borders_on_null)
{
    tile_range_t range = map_get_view_borders(NULL);

    cr_assert_eq(range.first.x, 0);
    cr_assert_eq(range.last.y, 0);
}

Test(map_get_view_borders, top_left_margins_are_clamped)
{
    map_t *map = map_create();
    tile_range_t range = {0};

    map_set_center(map, &(sfVector2f){0, 0});
    range = map_get_view_borders(map);
    cr_assert_eq(range.first.x, 0);
    cr_assert_eq(range.first.y, 0);
    map_destroy(map);
}

Test(map_get_view_borders, top_left_last_tile_has_margins)
{
    map_t *map = map_create();
    tile_range_t range = {0};

    map_set_center(map, &(sfVector2f){0, 0});
    range = map_get_view_borders(map);
    cr_assert_eq(range.last.x, 12);
    cr_assert_eq(range.last.y, 28);
    map_destroy(map);
}

Test(map_get_view_borders, bottom_right_is_clamped_to_map)
{
    map_t *map = map_create();
    tile_range_t range = {0};

    map_set_center(map, &(sfVector2f){100000, 100000});
    range = map_get_view_borders(map);
    cr_assert_eq(range.last.x, 51);
    cr_assert_eq(range.last.y, 102);
    map_destroy(map);
}

Test(map_get_view_borders, view_is_smaller_than_map)
{
    map_t *map = map_create();
    tile_range_t range = {0};

    map_set_center(map, &(sfVector2f){5000, 2500});
    range = map_get_view_borders(map);
    cr_assert(range.first.y > 0);
    cr_assert(range.last.y < 102);
    map_destroy(map);
}
