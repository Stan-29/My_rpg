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

Test(get_tab_pos_from_screen, center_of_first_tile)
{
    sfVector2f pos = {TILE_TO_WORLD_X(0, 0),
        TILE_TO_WORLD_Y(0, 0) + HALF_TILE_H};
    sfVector2i tile = get_tab_pos_from_screen(&pos);

    cr_assert_eq(tile.x, 0);
    cr_assert_eq(tile.y, 0);
}

Test(get_tab_pos_from_screen, col_and_row_are_not_swapped)
{
    sfVector2f pos = {TILE_TO_WORLD_X(24, 2),
        TILE_TO_WORLD_Y(24, 2) + HALF_TILE_H};
    sfVector2i tile = get_tab_pos_from_screen(&pos);

    cr_assert_eq(tile.x, 24);
    cr_assert_eq(tile.y, 2);
}

Test(get_tab_pos_from_screen, outside_map_is_negative)
{
    sfVector2f pos = {TILE_TO_WORLD_X(-1, -1),
        TILE_TO_WORLD_Y(-1, -1) + HALF_TILE_H};
    sfVector2i tile = get_tab_pos_from_screen(&pos);

    cr_assert_eq(tile.x, -1);
    cr_assert_eq(tile.y, -1);
}

Test(get_tab_pos_from_screen, null_pos)
{
    sfVector2i tile = get_tab_pos_from_screen(NULL);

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
