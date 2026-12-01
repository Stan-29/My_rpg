/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_teleport
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>

#include <stddef.h>

Test(map_teleport, beach_to_village)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(24, 2),
        TILE_TO_WORLD_Y(24, 2) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    cr_assert(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_VILLAGE);
    cr_assert_float_eq(pos.x, TILE_TO_WORLD_X(12, 46), 0.01);
    cr_assert_float_eq(pos.y, TILE_TO_WORLD_Y(12, 46) + HALF_TILE_H, 0.01);
    map_destroy(map);
}

Test(map_teleport, village_back_to_beach)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(12, 47),
        TILE_TO_WORLD_Y(12, 47) + HALF_TILE_H};

    map->current_map = MAP_VILLAGE;
    cr_assert(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_BEACH);
    cr_assert_float_eq(pos.x, TILE_TO_WORLD_X(24, 3), 0.01);
    cr_assert_float_eq(pos.y, TILE_TO_WORLD_Y(24, 3) + HALF_TILE_H, 0.01);
    map_destroy(map);
}

Test(map_teleport, arrival_is_free)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(24, 2),
        TILE_TO_WORLD_Y(24, 2) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    cr_assert(map_teleport(map, &pos));
    cr_assert_not(map_collides(map, &pos));
    cr_assert_not(map_teleport(map, &pos));
    map_destroy(map);
}

Test(map_teleport, normal_tile_changes_nothing)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(12, 12),
        TILE_TO_WORLD_Y(12, 12) + HALF_TILE_H};

    map->current_map = MAP_BEACH;
    cr_assert_not(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_BEACH);
    cr_assert_float_eq(pos.x, TILE_TO_WORLD_X(12, 12), 0.01);
    cr_assert_float_eq(pos.y, TILE_TO_WORLD_Y(12, 12) + HALF_TILE_H, 0.01);
    map_destroy(map);
}

Test(map_teleport, tp_tile_of_another_map_changes_nothing)
{
    map_t *map = map_create();
    sfVector2f pos = {TILE_TO_WORLD_X(24, 2),
        TILE_TO_WORLD_Y(24, 2) + HALF_TILE_H};

    map->current_map = MAP_FOREST;
    cr_assert_not(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_FOREST);
    map_destroy(map);
}

Test(map_teleport, outside_map_changes_nothing)
{
    map_t *map = map_create();
    sfVector2f pos = {-5000, -5000};

    cr_assert_not(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, STARTING_MAP);
    map_destroy(map);
}

Test(map_teleport, teleport_on_null)
{
    map_t *map = map_create();
    sfVector2f pos = {0, 0};

    cr_assert_not(map_teleport(NULL, &pos));
    cr_assert_not(map_teleport(map, NULL));
    cr_assert_eq(map->current_map, STARTING_MAP);
    map_destroy(map);
}
