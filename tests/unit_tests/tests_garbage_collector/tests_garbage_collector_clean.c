/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_garbage_collector_clean
*/
#include <criterion/criterion.h>

#include "garbage_collector/garbage_collector.h"

Test(garbage_collector_clean, clean_empty_list)
{
    garbage_collector_clean();
    cr_assert(garbage_collector_free(NULL) == NULL);
}

Test(garbage_collector_clean, malloc_after_clean)
{
    int *new_temp = NULL;

    garbage_collector_malloc(sizeof(int));
    garbage_collector_clean();
    new_temp = garbage_collector_malloc(sizeof(int));
    cr_assert(new_temp != NULL);
    cr_assert(*new_temp == 0);
    garbage_collector_clean();
}
