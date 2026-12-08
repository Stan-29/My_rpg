/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_stats
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <stddef.h>

const char *player_get_stat_name(stat_id_t stat)
{
    if (stat >= STAT_COUNT)
        return NULL;
    return stat_tab[stat].name;
}

void player_stats_set_base(int player_stats[])
{
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT; stat_id++) {
        player_stats[stat_id] = stat_tab[stat_id].base;
    }
}

void player_set_stats(player_t *player, const int stats[])
{
    if (!player || !stats)
        return;
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT; stat_id++) {
        player->stats.values[stat_id] = stats[stat_id];
    }
}
