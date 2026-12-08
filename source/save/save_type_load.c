/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_type_load
*/
#include "defines.h"

#include "save/save_internal.h" // IWYU pragma: keep

void save_load_uint(void *value, const char *str)
{
    int number = 0;

    if (save_read_number(&number, str) == ERROR || number < 0)
        return;
    *(unsigned int *)value = number;
}

void save_load_int(void *value, const char *str)
{
    int number = 0;

    if (save_read_number(&number, str) == ERROR)
        return;
    *(int *)value = number;
}

void save_load_float(void *value, const char *str)
{
    int number = 0;

    if (save_read_number(&number, str) == ERROR)
        return;
    *(float *)value = number;
}
