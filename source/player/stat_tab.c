/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** stat_tab
*/
#include "player/player_internal.h"

const stat_tab_t stat_tab[] = {
    [STAT_HP] = {100},
    [STAT_HP_MAX] = {100},
    [STAT_XP] = {0},
    [STAT_LEVEL] = {1},
    [STAT_ATTACK] = {10},
    [STAT_DEFENSE] = {5},
    [STAT_SPEED] = {PLAYER_SPEED},
};
