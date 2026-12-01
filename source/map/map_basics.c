/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_basics
*/
#include "defines.h"

#include "garbage_collector/garbage_collector.h"
#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep
#include "engine/engine.h"

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/Graphics/View.h>
#include <SFML/System/Vector2.h>
#include <SFML/Graphics/CircleShape.h>
#include <SFML/Graphics/VertexArray.h>

static unsigned int map_create_textures(map_t *map)
{
    for (unsigned int index = 0; index < FLOOR_COUNT; index++) {
        map->floor_textures[index] =
            sfTexture_createFromFile(floor_tab[index].filepath, NULL);
        if (!map->floor_textures[index])
            return ERROR;
    }
    for (unsigned int index = 0; index < OBJECT_COUNT; index++) {
        if (!object_tab[index].filepath)
            continue;
        map->object_textures[index] =
            sfTexture_createFromFile(object_tab[index].filepath, NULL);
        if (!map->object_textures[index])
            return ERROR;
    }
    map->sprite = sfSprite_create();
    if (!map->sprite)
        return ERROR;
    return OK;
}

map_t *map_create(void)
{
    map_t *map = garbage_collector_malloc(sizeof(map_t));

    if (!map)
        return map_destroy(map);
    map->sprite = NULL;
    map->camera = sfView_createFromRect((sfFloatRect){0, 0,
            FULL_SCREEN_WIDTH, FULL_SCREEN_HEIGHT});
    map->player_shape = mini_map_create_player();
    if (!map->camera || !map->player_shape)
        return map_destroy(map);
    if (map_create_textures(map) == ERROR)
        return map_destroy(map);
    for (unsigned int map_id = MAP_NONE + 1; map_id < MAP_COUNT; map_id++) {
        if (map_load(&map->maps[map_id], map_id) == ERROR ||
            mini_map_create(&map->maps[map_id]) == ERROR)
            return map_destroy(map);
    }
    map->current_map = STARTING_MAP;
    return map;
}

static void free_map(single_map_t *single_map)
{
    for (unsigned int row = 0; row < single_map->nb_row; row++) {
        if (single_map->map_floors && single_map->map_floors[row])
            garbage_collector_free(single_map->map_floors[row]);
        if (single_map->map_objects && single_map->map_objects[row])
            garbage_collector_free(single_map->map_objects[row]);
    }
    garbage_collector_free(single_map->map_floors);
    garbage_collector_free(single_map->map_objects);
    mini_map_destroy(single_map);
}

static void destroy_textures(map_t *map)
{
    for (unsigned int index = 0; index < FLOOR_COUNT; index++)
        if (map->floor_textures[index])
            sfTexture_destroy(map->floor_textures[index]);
    for (unsigned int index = 0; index < OBJECT_COUNT; index++)
        if (map->object_textures[index])
            sfTexture_destroy(map->object_textures[index]);
}

void *map_destroy(map_t *map)
{
    if (!map)
        return NULL;
    if (map->sprite)
        sfSprite_destroy(map->sprite);
    if (map->camera)
        sfView_destroy(map->camera);
    if (map->player_shape)
        sfCircleShape_destroy(map->player_shape);
    destroy_textures(map);
    for (unsigned int map_id = MAP_NONE + 1; map_id < MAP_COUNT; map_id++) {
        if (map->maps[map_id].map_objects || map->maps[map_id].map_floors)
            free_map(&map->maps[map_id]);
    }
    garbage_collector_free(map);
    return NULL;
}
