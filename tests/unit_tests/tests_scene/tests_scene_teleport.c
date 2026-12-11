/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_scene_teleport
*/
#include <criterion/criterion.h>

#include "types.h"

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep
#include "player/player.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/View.h>
#include <SFML/System/Vector2.h>

static scene_t *scene = NULL;

static void setup_scene(void)
{
    sfVector2f pos = {TILE_TO_WORLD_X(24, 2),
        TILE_TO_WORLD_Y(24, 2) + HALF_TILE_H};

    scene = scene_create(SCENE_GAME);
    cr_assert(scene != NULL);
    scene->game->map->current_map = MAP_BEACH;
    player_update_pos(scene->game->player, &pos);
    map_set_center(scene->game->map, &pos);
}

static void destroy_scene(void)
{
    scene_destroy(scene);
}

TestSuite(scene_teleport, .init = setup_scene, .fini = destroy_scene);

Test(scene_teleport, player_and_map_change)
{
    sfVector2f pos = {0};

    scene_update(scene, 0);
    pos = player_get_pos(scene->game->player);
    cr_assert_eq(scene->game->map->current_map, MAP_VILLAGE);
    cr_assert_float_eq(pos.x, TILE_TO_WORLD_X(12, 46), 0.01);
    cr_assert_float_eq(pos.y, TILE_TO_WORLD_Y(12, 46) + HALF_TILE_H, 0.01);
}

Test(scene_teleport, camera_follows_the_player)
{
    sfVector2f pos = {0};
    sfVector2f center = {0};

    scene_update(scene, 0);
    pos = player_get_pos(scene->game->player);
    center = sfView_getCenter(scene->game->map->camera);
    cr_assert_float_eq(center.x, pos.x, 0.01);
    cr_assert_float_eq(center.y, pos.y, 0.01);
}

Test(scene_teleport, does_not_teleport_back)
{
    scene_update(scene, 0);
    scene_update(scene, 0);
    cr_assert_eq(scene->game->map->current_map, MAP_VILLAGE);
}
