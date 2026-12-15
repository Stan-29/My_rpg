/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_collision
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep
#include "save/save.h"

#include <SFML/System/Vector2.h>

static map_t *map = NULL;

static void setup_map(void)
{
    single_map_t *beach = NULL;

    map = map_create();
    cr_assert(map != NULL);
    beach = &map->maps[MAP_BEACH];
    map->current_map = MAP_BEACH;
    beach->map_objects[0][0] = OBJECT_NONE;
    beach->map_objects[2][2] = OBJECT_TREE;
    beach->map_objects[beach->nb_row - 1][beach->nb_col - 1] = OBJECT_NONE;
    map->maps[MAP_VILLAGE].map_objects[2][2] = OBJECT_NONE;
}

static void destroy_map(void)
{
    map_destroy(map);
}

TestSuite(map_collides, .init = setup_map, .fini = destroy_map);

static sfVector2f tile_center(int col, int row)
{
    return (sfVector2f){TILE_TO_WORLD_X(col, row),
        TILE_TO_WORLD_Y(col, row) + HALF_TILE_H};
}

Test(map_collides, tree_tile_collides)
{
    sfVector2f pos = tile_center(2, 2);

    cr_assert(map_collides(map, &pos));
}

Test(map_collides, empty_tile_does_not_collide)
{
    sfVector2f pos = tile_center(0, 0);

    cr_assert_not(map_collides(map, &pos));
}

Test(map_collides, outside_map_collides)
{
    sfVector2f pos = {-5000, -5000};

    cr_assert(map_collides(map, &pos));
}

Test(map_collides, tile_after_last_col_collides)
{
    sfVector2f pos = tile_center(map->maps[MAP_BEACH].nb_col, 0);

    cr_assert(map_collides(map, &pos));
}

Test(map_collides, default_spawn_does_not_collide)
{
    map_t *start_map = map_create();

    start_map->current_map = STARTING_MAP;
    cr_assert_not(map_collides(start_map, &default_save.player.pos));
    map_destroy(start_map);
}

Test(map_collides, last_tile_is_inside_map)
{
    single_map_t *beach = &map->maps[MAP_BEACH];
    sfVector2f pos = tile_center(beach->nb_col - 1, beach->nb_row - 1);

    cr_assert_not(map_collides(map, &pos));
}

Test(map_collides, collision_follows_current_map)
{
    sfVector2f pos = tile_center(2, 2);

    map->current_map = MAP_VILLAGE;
    cr_assert_not(map_collides(map, &pos));
}

Test(map_collides, not_square_map_limits)
{
    single_map_t *beach = &map->maps[MAP_BEACH];
    sfVector2f inside = tile_center(15, 5);
    sfVector2f outside = tile_center(5, 15);

    beach->map_objects[5][15] = OBJECT_NONE;
    beach->map_objects[15][5] = OBJECT_NONE;
    beach->nb_row = 10;
    beach->nb_col = 20;
    cr_assert_not(map_collides(map, &inside));
    cr_assert(map_collides(map, &outside));
}

Test(map_collides, water_floor_collides)
{
    sfVector2f pos = tile_center(0, 0);

    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_WATER;
    cr_assert(map_collides(map, &pos));
}

Test(map_collides, grass_floor_does_not_collide)
{
    sfVector2f pos = tile_center(0, 0);

    map->maps[MAP_BEACH].map_floors[0][0] = FLOOR_GRASS;
    cr_assert_not(map_collides(map, &pos));
}

Test(map_collides, tree_on_grass_collides)
{
    sfVector2f pos = tile_center(2, 2);

    map->maps[MAP_BEACH].map_floors[2][2] = FLOOR_GRASS;
    cr_assert(map_collides(map, &pos));
}
