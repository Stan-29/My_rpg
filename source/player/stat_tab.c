/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** stat_tab
*/
#include "player/player_internal.h"

const stat_tab_t stat_tab[] = {
    [STAT_HP] = {100, 0, 999},
    [STAT_HP_MAX] = {100, 1, 999},
    [STAT_XP] = {0, 0, 9999},
    [STAT_LEVEL] = {1, 1, 99},
    [STAT_ATTACK] = {10, 0, 999},
    [STAT_DEFENSE] = {5, 0, 999},
    [STAT_SPEED] = {PLAYER_SPEED, 1, PLAYER_SPEED * 3},
};
