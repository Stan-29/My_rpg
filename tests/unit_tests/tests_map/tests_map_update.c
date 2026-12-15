/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_update
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/View.h>

Test(map_set_current, basic_set_current)
{
    map_t *map = map_create();

    map_set_current(map, MAP_FOREST);
    cr_assert_eq(map_get_current(map), MAP_FOREST);
    map_destroy(map);
}

Test(map_set_current, map_none_is_ignored)
{
    map_t *map = map_create();

    map_set_current(map, MAP_VILLAGE);
    map_set_current(map, MAP_NONE);
    cr_assert_eq(map_get_current(map), MAP_VILLAGE);
    map_destroy(map);
}

Test(map_set_current, out_of_bounds_is_ignored)
{
    map_t *map = map_create();

    map_set_current(map, MAP_VILLAGE);
    map_set_current(map, MAP_COUNT);
    cr_assert_eq(map_get_current(map), MAP_VILLAGE);
    map_destroy(map);
}

Test(map_set_current, set_current_on_null)
{
    map_set_current(NULL, MAP_BEACH);
}

Test(map_update_view, stopped_moves_toward_pos)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){3100, 1000},
        &(sfVector2f){0, 0}, 0.1f);
    cr_assert_float_eq(sfView_getCenter(map->camera).x,
        3000 + 100 * CAMERA_SMOOTH * 0.1f, 0.01);
    map_destroy(map);
}

Test(map_update_view, moving_targets_lookahead)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){3000, 1000},
        &(sfVector2f){1, 0}, 0.1f);
    cr_assert_float_eq(sfView_getCenter(map->camera).x,
        3000 + CAMERA_LOOKAHEAD * CAMERA_SMOOTH * 0.1f, 0.01);
    map_destroy(map);
}

Test(map_update_view, big_dt_lands_on_target)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){3050, 1000}, &(sfVector2f){0, 1}, 10);
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 3050, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y,
        1000 + CAMERA_LOOKAHEAD, 0.01);
    map_destroy(map);
}

Test(map_update_view, moves_inside_map)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){3100, 1100}, &(sfVector2f){0, 0}, 10);
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 3100, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y, 1100, 0.01);
    map_destroy(map);
}

Test(map_update_view, left_target_stops_at_border)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){-10000, 1000},
        &(sfVector2f){0, 0}, 10);
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 1152, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y, 1000, 0.01);
    map_destroy(map);
}

Test(map_update_view, right_target_stops_at_border)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){10000, 1000}, &(sfVector2f){1, 0}, 10);
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 8736, 0.01);
    map_destroy(map);
}

Test(map_update_view, stuck_left_still_moves_up)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){0, 1500});
    map_update_view(map, &(sfVector2f){0, 1300}, &(sfVector2f){0, -1}, 10);
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 1152, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y, 1000, 0.01);
    map_destroy(map);
}

Test(map_update_view, bottom_target_stops_at_border)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    map_update_view(map, &(sfVector2f){3000, 10000}, &(sfVector2f){0, 1}, 10);
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 3000, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y, 4456, 0.01);
    map_destroy(map);
}

Test(map_update_view, update_view_on_null)
{
    map_t *map = map_create();

    map_update_view(NULL, &(sfVector2f){0, 0}, &(sfVector2f){0, 0}, 1);
    map_update_view(map, NULL, &(sfVector2f){0, 0}, 1);
    map_update_view(map, &(sfVector2f){0, 0}, NULL, 1);
    map_set_center(map, NULL);
    cr_assert(map != NULL);
    map_destroy(map);
}

Test(map_set_center, basic_set_center)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){3000, 1000});
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 3000, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y, 1000, 0.01);
    map_destroy(map);
}

Test(map_set_center, first_tile_is_pushed_inside)
{
    map_t *map = map_create();

    map_set_center(map, &(sfVector2f){288, 148});
    cr_assert_float_eq(sfView_getCenter(map->camera).x, 1152, 0.01);
    cr_assert_float_eq(sfView_getCenter(map->camera).y, 736, 0.01);
    map_destroy(map);
}

Test(map_set_center, set_center_on_null)
{
    map_set_center(NULL, &(sfVector2f){0, 0});
}
