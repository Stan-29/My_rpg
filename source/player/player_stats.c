/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_stats
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

void player_stats_set_base(int player_stats[])
{
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT; stat_id++) {
        player_stats[stat_id] = stat_tab[stat_id].base;
    }
}
