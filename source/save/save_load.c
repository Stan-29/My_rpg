/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_load
*/
#include "defines.h"

#include "garbage_collector/garbage_collector.h"
#include "save/save.h"
#include "save/save_internal.h" // IWYU pragma: keep

#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

char *save_read_file(const char *save_path)
{
    char *buffer = NULL;
    int file_descriptor = open(save_path, O_RDONLY);
    int bytes_read = 0;

    if (file_descriptor == -1)
        return NULL;
    buffer = garbage_collector_malloc(sizeof(char) * SAVE_BUFFER_SIZE);
    if (buffer != NULL)
        bytes_read = read(file_descriptor, buffer, SAVE_BUFFER_SIZE - 1);
    close(file_descriptor);
    if (bytes_read <= 0) {
        garbage_collector_free(buffer);
        return NULL;
    }
    buffer[bytes_read] = '\0';
    return buffer;
}

static unsigned int get_value_index(const char *line)
{
    unsigned int index = 0;

    while (line[index] != '\0') {
        if (strncmp(&line[index], SAVE_SEPARATOR, SAVE_SEPARATOR_LEN) == 0)
            return index + SAVE_SEPARATOR_LEN;
        index += 1;
    }
    return index;
}

static unsigned int read_digits(int *number, const char *str)
{
    unsigned int index = 0;

    *number = 0;
    while (str[index] >= '0' && str[index] <= '9') {
        if (index == SAVE_MAX_DIGITS)
            return ERROR;
        *number = *number * 10 + str[index] - '0';
        index += 1;
    }
    if (str[index] != '\n' && str[index] != '\0')
        return ERROR;
    return OK;
}

unsigned int save_read_number(int *number, const char *str)
{
    unsigned int index = 0;
    int sign = 1;

    if (str[index] == '-') {
        sign = -1;
        index += 1;
    }
    if (str[index] < '0' || str[index] > '9')
        return ERROR;
    if (read_digits(number, &str[index]) == ERROR)
        return ERROR;
    *number *= sign;
    return OK;
}

static void load_fields(save_t *save, const char *buffer)
{
    const save_field_t *field = NULL;
    const char *line = NULL;

    for (unsigned int field_id = 0; save_field_tab[field_id].key != NULL;
        field_id++) {
        field = &save_field_tab[field_id];
        line = save_find_line(buffer, field->key);
        if (line != NULL)
            save_type_tab[field->type].load((char *)save + field->offset,
                &line[get_value_index(line)]);
    }
}

void save_load(save_t *save, const char *buffer)
{
    if (!save)
        return;
    save_set_default(save);
    if (buffer != NULL)
        load_fields(save, buffer);
}
