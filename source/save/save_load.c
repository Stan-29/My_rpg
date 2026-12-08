/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_load
*/
#include "garbage_collector/garbage_collector.h"
#include "player/player.h"
#include "save/save.h"

#include <stddef.h>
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

    while (line[index] != ':')
        index += 1;
    return index + 2;
}

static void load_stat_value(int *stat, const char *line)
{
    unsigned int index = get_value_index(line);

    if (line[index] < '0' || line[index] > '9')
        return;
    *stat = 0;
    while (line[index] >= '0' && line[index] <= '9') {
        *stat = *stat * 10 + line[index] - '0';
        index += 1;
    }
}

void save_load_stats(int stats[], const char *buffer)
{
    const char *line = NULL;

    player_stats_set_base(stats);
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT; stat_id++) {
        line = save_find_line(buffer, player_get_stat_name(stat_id));
        if (line != NULL)
            load_stat_value(&stats[stat_id], line);
    }
}
