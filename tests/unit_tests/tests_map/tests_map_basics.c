/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_map_basics
*/
#include <criterion/criterion.h>

#include "map/map.h"
#include "map/map_internal.h" // IWYU pragma: keep

Test(map_create, basic_create)
{
    map_t *map = map_create();

    cr_assert(map != NULL);
    map_destroy(map);
}

Test(map_destroy, destroy_on_null)
{
    cr_assert_null(map_destroy(NULL));
}
