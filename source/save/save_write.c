/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_write
*/
#include "defines.h"

#include "save/save.h"
#include "save/save_internal.h" // IWYU pragma: keep

#include <unistd.h>
#include <fcntl.h>

static unsigned int write_str(int file_descriptor, const char *str)
{
    size_t len = 0;
    ssize_t ret = 0;

    while (str[len] != '\0')
        len += 1;
    ret = write(file_descriptor, str, len);
    if (ret < 0 || (size_t)ret != len)
        return ERROR;
    return OK;
}

static unsigned int write_digits(int file_descriptor, unsigned int number)
{
    char digit = '0' + number % 10;

    if (number >= 10 && write_digits(file_descriptor, number / 10) == ERROR)
        return ERROR;
    if (write(file_descriptor, &digit, 1) != 1)
        return ERROR;
    return OK;
}

unsigned int save_write_number(int file_descriptor, int number)
{
    if (number >= 0)
        return write_digits(file_descriptor, number);
    if (write(file_descriptor, "-", 1) != 1)
        return ERROR;
    return write_digits(file_descriptor, -(unsigned int)number);
}

static unsigned int write_field_line(int file_descriptor, const save_t *save,
    const save_field_t *field)
{
    if (write_str(file_descriptor, field->key) == ERROR)
        return ERROR;
    if (write_str(file_descriptor, SAVE_SEPARATOR) == ERROR)
        return ERROR;
    if (save_type_tab[field->type].write(file_descriptor,
            (const char *)save + field->offset) == ERROR)
        return ERROR;
    return write_str(file_descriptor, "\n");
}

unsigned int save_write(unsigned int slot, const save_t *save)
{
    int file_descriptor = 0;
    unsigned int return_value = OK;

    if (slot >= SAVE_COUNT || !save)
        return ERROR;
    file_descriptor = open(save_path_tab[slot],
        O_WRONLY | O_CREAT | O_TRUNC, SAVE_FILE_MODE);
    if (file_descriptor == -1)
        return ERROR;
    for (unsigned int field_id = 0; save_field_tab[field_id].key != NULL &&
        return_value == OK; field_id++)
        return_value = write_field_line(file_descriptor, save,
            &save_field_tab[field_id]);
    close(file_descriptor);
    return return_value;
}
