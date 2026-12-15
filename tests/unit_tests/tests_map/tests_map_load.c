/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_load
*/
#include <criterion/criterion.h>

#include "defines.h"

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

Test(map_load, basic_load)
{
    single_map_t map = {0};

    cr_assert(map_load(&map, MAP_BEACH) == OK);
    cr_assert_eq(map.nb_row, map_tab[MAP_BEACH].nb_row);
    cr_assert_eq(map.nb_col, map_tab[MAP_BEACH].nb_col);
    cr_assert(map.map_floors[0][0] < FLOOR_COUNT);
    cr_assert(map.map_objects[0][0] < OBJECT_COUNT);
}

Test(map_load, every_map_is_52_by_103)
{
    map_t *map = map_create();

    cr_assert(map->maps[MAP_BEACH].nb_col == 52 &&
        map->maps[MAP_VILLAGE].nb_col == 52 &&
        map->maps[MAP_FOREST].nb_col == 52);
    cr_assert(map->maps[MAP_BEACH].nb_row == 103 &&
        map->maps[MAP_VILLAGE].nb_row == 103 &&
        map->maps[MAP_FOREST].nb_row == 103);
    map_destroy(map);
}

Test(map_load, missing_file)
{
    single_map_t map = {0};

    chdir("./saves");
    cr_assert(map_load(&map, MAP_BEACH) == ERROR);
}

Test(map_load, line_too_short)
{
    single_map_t map = {0};
    FILE *file = NULL;
    unsigned int result = OK;

    mkdir("./saves/tests_map_short", 0755);
    chdir("./saves/tests_map_short");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    file = fopen("./ressource/maps/beach_floor.data", "w");
    fprintf(file, "0 0 0\n");
    fclose(file);
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_short");
    cr_assert(result == ERROR);
}

Test(map_load, line_too_long)
{
    single_map_t map = {0};
    FILE *file = NULL;
    unsigned int result = OK;

    mkdir("./saves/tests_map_long", 0755);
    chdir("./saves/tests_map_long");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    file = fopen("./ressource/maps/beach_floor.data", "w");
    fprintf(file, "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ");
    fprintf(file, "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ");
    fprintf(file, "0\n");
    fclose(file);
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_long");
    cr_assert(result == ERROR);
}

Test(map_load, invalid_char_after_numbers)
{
    single_map_t map = {0};
    FILE *file = NULL;
    unsigned int result = OK;

    mkdir("./saves/tests_map_char", 0755);
    chdir("./saves/tests_map_char");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    file = fopen("./ressource/maps/beach_floor.data", "w");
    fprintf(file, "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ");
    fprintf(file, "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ");
    fprintf(file, "x\n");
    fclose(file);
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_char");
    cr_assert(result == ERROR);
}

Test(map_load, wrong_row_count)
{
    single_map_t map = {0};
    FILE *file = NULL;
    unsigned int result = OK;

    mkdir("./saves/tests_map_rows", 0755);
    chdir("./saves/tests_map_rows");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    file = fopen("./ressource/maps/beach_floor.data", "w");
    fprintf(file, "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ");
    fprintf(file, "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n");
    fclose(file);
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_rows");
    cr_assert(result == ERROR);
}

Test(map_load, negative_value)
{
    single_map_t map = {0};
    FILE *file = NULL;
    unsigned int result = OK;

    mkdir("./saves/tests_map_negative", 0755);
    chdir("./saves/tests_map_negative");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    file = fopen("./ressource/maps/beach_floor.data", "w");
    fprintf(file, "-1 0 0\n");
    fclose(file);
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_negative");
    cr_assert(result == ERROR);
}

Test(map_load, value_overflowing_int)
{
    single_map_t map = {0};
    unsigned int result = OK;

    mkdir("./saves/tests_map_overflow", 0755);
    chdir("./saves/tests_map_overflow");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    system("sed -E '1s/^[0-9]+/4294967297/' ../../ressource/maps/"
        "beach_floor.data > ./ressource/maps/beach_floor.data");
    symlink("../../../../ressource/maps/beach_object.data",
        "./ressource/maps/beach_object.data");
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    unlink("./ressource/maps/beach_object.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_overflow");
    cr_assert(result == ERROR);
}

Test(map_load, floor_id_too_big)
{
    single_map_t map = {0};
    unsigned int result = OK;

    mkdir("./saves/tests_map_floor_id", 0755);
    chdir("./saves/tests_map_floor_id");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    system("sed -E '1s/^[0-9]+/7/' ../../ressource/maps/"
        "beach_floor.data > ./ressource/maps/beach_floor.data");
    symlink("../../../../ressource/maps/beach_object.data",
        "./ressource/maps/beach_object.data");
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    unlink("./ressource/maps/beach_object.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_floor_id");
    cr_assert(result == ERROR);
}

Test(map_load, object_id_too_big)
{
    single_map_t map = {0};
    unsigned int result = OK;

    mkdir("./saves/tests_map_object_id", 0755);
    chdir("./saves/tests_map_object_id");
    mkdir("./ressource", 0755);
    mkdir("./ressource/maps", 0755);
    symlink("../../../../ressource/maps/beach_floor.data",
        "./ressource/maps/beach_floor.data");
    system("sed -E '1s/^[0-9]+/10/' ../../ressource/maps/"
        "beach_object.data > ./ressource/maps/beach_object.data");
    result = map_load(&map, MAP_BEACH);
    unlink("./ressource/maps/beach_floor.data");
    unlink("./ressource/maps/beach_object.data");
    rmdir("./ressource/maps");
    rmdir("./ressource");
    chdir("../..");
    rmdir("./saves/tests_map_object_id");
    cr_assert(result == ERROR);
}
