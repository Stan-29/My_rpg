/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_check
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>

Test(map_tile_from_world, center_of_first_tile)
{
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};
    sfVector2i tile = map_tile_from_world(&pos);

    cr_assert_eq(tile.x, 0);
    cr_assert_eq(tile.y, 0);
}

Test(tile_to_world, odd_row_is_shifted_half_tile)
{
    cr_assert_float_eq(TILE_TO_WORLD_X(0, 1), 96, 0.01);
    cr_assert_float_eq(TILE_TO_WORLD_Y(0, 1), 148, 0.01);
}

Test(tile_to_world, even_row_is_not_shifted)
{
    cr_assert_float_eq(TILE_TO_WORLD_X(3, 4), 576, 0.01);
    cr_assert_float_eq(TILE_TO_WORLD_Y(3, 4), 292, 0.01);
}

Test(tile_to_world, odd_row_with_col_3)
{
    cr_assert_float_eq(TILE_TO_WORLD_X(3, 5), 672, 0.01);
    cr_assert_float_eq(TILE_TO_WORLD_Y(3, 5), 340, 0.01);
}

Test(tile_to_world, last_tile)
{
    cr_assert_float_eq(TILE_TO_WORLD_X(51, 102), 9792, 0.01);
    cr_assert_float_eq(TILE_TO_WORLD_Y(51, 102), 4996, 0.01);
}

Test(map_tile_from_world, center_of_col_3_row_5)
{
    sfVector2i tile = map_tile_from_world(&(sfVector2f){672, 388});

    cr_assert_eq(tile.x, 3);
    cr_assert_eq(tile.y, 5);
}

Test(map_tile_from_world, center_of_last_tile)
{
    sfVector2i tile = map_tile_from_world(&(sfVector2f){9792, 5044});

    cr_assert_eq(tile.x, 51);
    cr_assert_eq(tile.y, 102);
}

Test(map_tile_from_world, round_trip_second_col)
{
    sfVector2f pos = {TILE_TO_WORLD_X(1, 0),
        TILE_TO_WORLD_Y(1, 0) + HALF_TILE_H};
    sfVector2i tile = map_tile_from_world(&pos);

    cr_assert_eq(tile.x, 1);
    cr_assert_eq(tile.y, 0);
}

Test(map_tile_from_world, round_trip_second_row)
{
    sfVector2f pos = {TILE_TO_WORLD_X(0, 1),
        TILE_TO_WORLD_Y(0, 1) + HALF_TILE_H};
    sfVector2i tile = map_tile_from_world(&pos);

    cr_assert_eq(tile.x, 0);
    cr_assert_eq(tile.y, 1);
}

Test(map_tile_from_world, round_trip_col_3_row_4)
{
    sfVector2f pos = {TILE_TO_WORLD_X(3, 4),
        TILE_TO_WORLD_Y(3, 4) + HALF_TILE_H};
    sfVector2i tile = map_tile_from_world(&pos);

    cr_assert_eq(tile.x, 3);
    cr_assert_eq(tile.y, 4);
}

Test(map_tile_from_world, just_before_right_corner)
{
    sfVector2i tile = map_tile_from_world(&(sfVector2f){95, 148});

    cr_assert_eq(tile.x, 0);
    cr_assert_eq(tile.y, 0);
}

Test(map_tile_from_world, just_after_right_corner)
{
    sfVector2i tile = map_tile_from_world(&(sfVector2f){97, 148});

    cr_assert_eq(tile.x, 1);
    cr_assert_eq(tile.y, 0);
}

Test(map_tile_from_world, just_below_bottom_corner)
{
    sfVector2i tile = map_tile_from_world(&(sfVector2f){0, 197});

    cr_assert_eq(tile.x, 0);
    cr_assert_eq(tile.y, 2);
}

Test(map_tile_from_world, between_two_tiles_is_odd_row)
{
    sfVector2i tile = map_tile_from_world(&(sfVector2f){96, 150});

    cr_assert_eq(tile.x, 0);
    cr_assert_eq(tile.y, 1);
}

Test(map_tile_from_world, col_and_row_are_not_swapped)
{
    sfVector2f pos = {TILE_TO_WORLD_X(24, 2),
        TILE_TO_WORLD_Y(24, 2) + HALF_TILE_H};
    sfVector2i tile = map_tile_from_world(&pos);

    cr_assert_eq(tile.x, 24);
    cr_assert_eq(tile.y, 2);
}

Test(map_tile_from_world, outside_map_is_negative)
{
    sfVector2f pos = {TILE_TO_WORLD_X(-1, -1),
        TILE_TO_WORLD_Y(-1, -1) + HALF_TILE_H};
    sfVector2i tile = map_tile_from_world(&pos);

    cr_assert_eq(tile.x, -1);
    cr_assert_eq(tile.y, -1);
}

Test(map_tile_from_world, null_pos)
{
    sfVector2i tile = map_tile_from_world(NULL);

    cr_assert_eq(tile.x, -1);
    cr_assert_eq(tile.y, -1);
}

Test(map_collides, null_params)
{
    map_t *map = map_create();

    cr_assert(map_collides(NULL, &(sfVector2f){0, 0}) == true);
    cr_assert(map_collides(map, NULL) == true);
    map_destroy(map);
}
