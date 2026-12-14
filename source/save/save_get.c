/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_get
*/
#include "save/save.h"

#include <stdbool.h>
#include <stddef.h>

static bool is_key_line(const char *buffer, unsigned int index,
    const char *key)
{
    for (unsigned int key_ind = 0; key[key_ind] != '\0'; key_ind++) {
        if (buffer[index] != key[key_ind])
            return false;
        index += 1;
    }
    if (buffer[index] == ' ' && buffer[index + 1] == ':' &&
        buffer[index + 2] == ' ')
        return true;
    return false;
}

const char *save_find_line(const char *buffer, const char *key)
{
    unsigned int index = 0;

    if (!buffer || !key)
        return NULL;
    while (buffer[index] != '\0') {
        if (is_key_line(buffer, index, key))
            return &buffer[index];
        while (buffer[index] != '\0' && buffer[index] != '\n')
            index += 1;
        if (buffer[index] == '\n')
            index += 1;
    }
    return NULL;
}

void save_set_default(save_t *save)
{
    if (!save)
        return;
    *save = default_save;
    player_stats_set_base(save->player.stats);
}
