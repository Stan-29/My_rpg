/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map_load
*/
#include "defines.h"

#include "garbage_collector/garbage_collector.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static unsigned int check_map(single_map_t *map)
{
    int row = 0;
    int col = 0;

    for (unsigned int i = 0; i < map->nb_col * map->nb_row; i++) {
        row = i / map->nb_col;
        col = i % map->nb_col;
        if (map->map_floors[row][col] >= FLOOR_COUNT ||
            map->map_objects[row][col] >= OBJECT_COUNT)
            return ERROR;
    }
    return OK;
}

static bool is_line_end(const char *str)
{
    unsigned int index = 0;

    while (str[index] == ' ' || str[index] == '\t')
        index += 1;
    return str[index] == '\n' || str[index] == '\0';
}

static unsigned int fill_row(int **map,
    unsigned int row, char *line, unsigned int map_id)
{
    char *ptr = line;
    char *end = NULL;
    long nb = 0;
    unsigned int col = 0;

    nb = strtol(ptr, &end, 10);
    while (end != ptr) {
        ptr = end;
        if (nb < 0 || nb > INT_MAX || col >= map_tab[map_id].nb_col)
            return ERROR;
        map[row][col] = nb;
        col += 1;
        nb = strtol(ptr, &end, 10);
    }
    if (col != map_tab[map_id].nb_col || !is_line_end(ptr))
        return ERROR;
    return OK;
}

static unsigned int close_and_return(char *line, FILE *file,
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
            return close_and_return(line, file, ERROR);
        row += 1;
        len = getline(&line, &size, file);
    }
    if (row != map_tab[map_id].nb_row)
        return close_and_return(line, file, ERROR);
    return close_and_return(line, file, OK);
}

static unsigned int alloc_map(single_map_t *map)
{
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
    return OK;
}

unsigned int map_load(single_map_t *map, unsigned int map_id)
{
    map->nb_col = map_tab[map_id].nb_col;
    map->nb_row = map_tab[map_id].nb_row;
    if (alloc_map(map) == ERROR)
        return ERROR;
    if (fill_map_with_path(map->map_floors, map_id,
            map_tab[map_id].floor_filepath) == ERROR
        || fill_map_with_path(map->map_objects, map_id,
            map_tab[map_id].object_filepath) == ERROR)
        return ERROR;
    return check_map(map);
}
