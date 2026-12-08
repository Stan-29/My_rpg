/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_type
*/
#include "save/save_internal.h" // IWYU pragma: keep

unsigned int save_write_uint(int file_descriptor, const void *value)
{
    return save_write_number(file_descriptor, *(const unsigned int *)value);
}

unsigned int save_write_int(int file_descriptor, const void *value)
{
    return save_write_number(file_descriptor, *(const int *)value);
}

unsigned int save_write_float(int file_descriptor, const void *value)
{
    int number = *(const float *)value;

    return save_write_number(file_descriptor, number);
}
