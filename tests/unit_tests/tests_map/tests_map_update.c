/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_update
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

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
    map_t *map = NULL;

    map_set_current(map, MAP_BEACH);
    cr_assert(map == NULL);
}
