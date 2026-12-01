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

#include <stdbool.h>
#include <stddef.h>

static map_t *map = NULL;

static void setup_map(void)
{
    map = map_create();
    cr_assert(map != NULL);
}

static void destroy_map(void)
{
    map_destroy(map);
}

TestSuite(map_teleport, .init = setup_map, .fini = destroy_map);

static sfVector2f tile_center(int col, int row)
{
    return (sfVector2f){TILE_TO_WORLD_X(col, row),
        TILE_TO_WORLD_Y(col, row) + HALF_TILE_H};
}

static sfVector2f tp_center(unsigned int id)
{
    return tile_center((int)tp_infos[id].original_pos.x,
        (int)tp_infos[id].original_pos.y);
}

Test(map_teleport, beach_to_village)
{
    sfVector2f pos = tile_center(24, 2);
    sfVector2f expected = tile_center(12, 46);

    map->current_map = MAP_BEACH;
    cr_assert(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_VILLAGE);
    cr_assert_float_eq(pos.x, expected.x, 0.01);
    cr_assert_float_eq(pos.y, expected.y, 0.01);
}

Test(map_teleport, village_back_to_beach)
{
    sfVector2f pos = tile_center(12, 47);
    sfVector2f expected = tile_center(24, 3);

    map->current_map = MAP_VILLAGE;
    cr_assert(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_BEACH);
    cr_assert_float_eq(pos.x, expected.x, 0.01);
    cr_assert_float_eq(pos.y, expected.y, 0.01);
}

Test(map_teleport, normal_tile_changes_nothing)
{
    sfVector2f pos = tile_center(12, 12);
    sfVector2f start = pos;

    map->current_map = MAP_BEACH;
    cr_assert_not(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_BEACH);
    cr_assert_float_eq(pos.x, start.x, 0.01);
    cr_assert_float_eq(pos.y, start.y, 0.01);
}

Test(map_teleport, tp_tile_of_another_map_changes_nothing)
{
    sfVector2f pos = tile_center(24, 2);

    map->current_map = MAP_FOREST;
    cr_assert_not(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, MAP_FOREST);
}

Test(map_teleport, outside_map_changes_nothing)
{
    sfVector2f pos = {-5000, -5000};

    cr_assert_not(map_teleport(map, &pos));
    cr_assert_eq(map->current_map, STARTING_MAP);
}

Test(map_teleport, teleport_on_null)
{
    sfVector2f pos = tile_center(24, 2);

    cr_assert_not(map_teleport(NULL, &pos));
    cr_assert_not(map_teleport(map, NULL));
    cr_assert_eq(map->current_map, STARTING_MAP);
}

Test(map_teleport, every_tp_leads_to_its_map)
{
    sfVector2f pos = {0};

    for (unsigned int id = 0; tp_infos[id].original_map != MAP_NONE; id++) {
        pos = tp_center(id);
        map->current_map = tp_infos[id].original_map;
        cr_assert(map_teleport(map, &pos), "tp %u not found", id);
        cr_assert_eq(map->current_map, tp_infos[id].new_map,
            "tp %u leads to the wrong map", id);
    }
}

Test(map_teleport, every_tp_can_be_reached)
{
    sfVector2f pos = {0};

    for (unsigned int id = 0; tp_infos[id].original_map != MAP_NONE; id++) {
        pos = tp_center(id);
        map->current_map = tp_infos[id].original_map;
        cr_assert_not(map_collides(map, &pos), "tp %u is in a wall", id);
    }
}

Test(map_teleport, every_arrival_is_free)
{
    sfVector2f pos = {0};

    for (unsigned int id = 0; tp_infos[id].original_map != MAP_NONE; id++) {
        pos = tp_center(id);
        map->current_map = tp_infos[id].original_map;
        map_teleport(map, &pos);
        cr_assert_not(map_collides(map, &pos), "tp %u arrives in a wall", id);
    }
}

Test(map_teleport, no_arrival_is_on_a_tp)
{
    sfVector2f pos = {0};

    for (unsigned int id = 0; tp_infos[id].original_map != MAP_NONE; id++) {
        pos = tp_center(id);
        map->current_map = tp_infos[id].original_map;
        map_teleport(map, &pos);
        cr_assert_not(map_teleport(map, &pos), "tp %u arrives on a tp", id);
    }
}
