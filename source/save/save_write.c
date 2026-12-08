/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_write
*/
#include "defines.h"

#include "player/player.h"
#include "save/save.h"

#include <unistd.h>
#include <fcntl.h>

static unsigned int write_str(int file_descriptor, const char *str)
{
    unsigned int len = 0;

    while (str[len] != '\0')
        len += 1;
    if (write(file_descriptor, str, len) != len)
        return ERROR;
    return OK;
}

static unsigned int write_number(int file_descriptor, unsigned int number)
{
    char digit = '0' + number % 10;

    if (number >= 10 && write_number(file_descriptor, number / 10) == ERROR)
        return ERROR;
    if (write(file_descriptor, &digit, 1) != 1)
        return ERROR;
    return OK;
}

static unsigned int write_stat_line(int file_descriptor, player_t *player,
    stat_id_t stat)
{
    if (write_str(file_descriptor, player_get_stat_name(stat)) == ERROR)
        return ERROR;
    if (write_str(file_descriptor, SAVE_SEPARATOR) == ERROR)
        return ERROR;
    if (write_number(file_descriptor, player_get_stat(player, stat)) == ERROR)
        return ERROR;
    return write_str(file_descriptor, "\n");
}

unsigned int save_write(unsigned int slot, player_t *player)
{
    int file_descriptor = 0;
    unsigned int return_value = OK;

    if (slot >= SAVE_COUNT || !player)
        return ERROR;
    file_descriptor = open(save_path_tab[slot],
        O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file_descriptor == -1)
        return ERROR;
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT &&
        return_value == OK; stat_id++)
        return_value = write_stat_line(file_descriptor, player, stat_id);
    close(file_descriptor);
    return return_value;
}
