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

#include <stdio.h>
#include <stdlib.h>

static map_t *map_create_textures(map_t *map)
{
    for (unsigned int index = 0; index < FLOOR_COUNT; index++) {
        map->floor_textures[index] =
            sfTexture_createFromFile(floor_tab[index].filepath, NULL);
        if (!map->floor_textures[index])
            return map_destroy(map);
    }
    for (unsigned int index = 0; index < OBJECT_COUNT; index++) {
        if (!object_tab[index].filepath)
            continue;
        map->object_textures[index] =
            sfTexture_createFromFile(object_tab[index].filepath, NULL);
        if (!map->object_textures[index])
            return map_destroy(map);
    }
    map->sprite = sfSprite_create();
    if (!map->sprite)
        return map_destroy(map);
    return map;
}

static unsigned int check_map(single_map_t *map)
{
    unsigned int ret = OK;

    for (unsigned int row = 0; row < map->nb_row; row++) {
        for (unsigned int col = 0; col < map->nb_col; col++) {
            ret = (map->map_floors[row][col] < FLOOR_COUNT) ? ret : ERROR;
            ret = (map->map_objects[row][col] < OBJECT_COUNT) ? ret : ERROR;
        }
    }
    return ret;
}

static unsigned int fill_row(int **map,
    unsigned int row, char *line, unsigned int map_id)
{
    char *ptr = line;
    char *end = NULL;
    int nb = 0;
    unsigned int col = 0;

    nb = strtol(ptr, &end, 10);
    while (end != ptr) {
        ptr = end;
        if (col >= map_tab[map_id].nb_col)
            return ERROR;
        map[row][col] = nb;
        col += 1;
        nb = strtol(ptr, &end, 10);
    }
    if (col != map_tab[map_id].nb_col)
        return ERROR;
    return OK;
}

static unsigned int return_func(char *line, FILE *file,
    unsigned int return_value)
{
    free(line);
    fclose(file);
    return return_value;
}

static unsigned int fill_map_with_path(int **map, unsigned int map_id,
    const char *filepath)
{
    FILE *file = fopen(filepath, "r");
    char *line = NULL;
    size_t size = 0;
    ssize_t len = 0;
    unsigned int row = 0;

    if (!file)
        return ERROR;
    len = getline(&line, &size, file);
    while (len != -1) {
        if (row >= map_tab[map_id].nb_row ||
            fill_row(map, row, line, map_id) == ERROR)
            return return_func(line, file, ERROR);
        row += 1;
        len = getline(&line, &size, file);
    }
    if (row != map_tab[map_id].nb_row)
        return return_func(line, file, ERROR);
    return return_func(line, file, OK);
}

static unsigned int fill_single_map(single_map_t *map, unsigned int map_id)
{
    map->nb_col = map_tab[map_id].nb_col;
    map->nb_row = map_tab[map_id].nb_row;
    map->map_floors = garbage_collector_malloc(sizeof(int *) * map->nb_row);
    map->map_objects = garbage_collector_malloc(sizeof(int *) * map->nb_row);
    if (!map->map_floors || !map->map_objects)
        return ERROR;
    for (unsigned int row = 0; row < map->nb_row; row++) {
        map->map_floors[row] = garbage_collector_malloc(sizeof(int)
            * map->nb_col);
        map->map_objects[row] = garbage_collector_malloc(sizeof(int)
            * map->nb_col);
        if (!map->map_floors[row] || !map->map_objects[row])
            return ERROR;
    }
    if (fill_map_with_path(map->map_floors, map_id,
            map_tab[map_id].floor_filepath) == ERROR
        || fill_map_with_path(map->map_objects, map_id,
            map_tab[map_id].object_filepath) == ERROR)
        return ERROR;
    return check_map(map);
}

map_t *map_create(void)
{
    map_t *map = garbage_collector_malloc(sizeof(map_t));

    if (!map)
        return map_destroy(map);
    map->sprite = NULL;
    map->camera = sfView_createFromRect((sfFloatRect){0, 0,
            FULL_SCREEN_WIDTH, FULL_SCREEN_HEIGHT});
    for (unsigned int index = 0; index < FLOOR_COUNT; index++)
        map->floor_textures[index] = NULL;
    for (unsigned int index = 0; index < OBJECT_COUNT; index++)
        map->object_textures[index] = NULL;
    for (unsigned int map_id = MAP_NONE + 1; map_id < MAP_COUNT; map_id++) {
        if (fill_single_map(&map->maps[map_id], map_id) == ERROR)
            return map_destroy(map);
    }
    map->current_map = STARTING_MAP;
    return map_create_textures(map);
}

void *map_destroy(map_t *map)
{
    if (!map)
        return NULL;
    if (map->sprite)
        sfSprite_destroy(map->sprite);
    if (map->camera)
        sfView_destroy(map->camera);
    for (unsigned int index = 0; index < FLOOR_COUNT; index++)
        if (map->floor_textures[index])
            sfTexture_destroy(map->floor_textures[index]);
    for (unsigned int index = 0; index < OBJECT_COUNT; index++)
        if (map->object_textures[index])
            sfTexture_destroy(map->object_textures[index]);
    garbage_collector_free(map);
    return NULL;
}
