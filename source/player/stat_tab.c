/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** stat_tab
*/
#include "player/player_internal.h"

const stat_tab_t stat_tab[] = {
    [STAT_HP] = {"Hp", 100},
    [STAT_HP_MAX] = {"Hp max", 100},
    [STAT_XP] = {"Xp", 0},
    [STAT_LEVEL] = {"Level", 1},
    [STAT_ATTACK] = {"Attack", 10},
    [STAT_DEFENSE] = {"Defense", 5},
    [STAT_SPEED] = {"Speed", PLAYER_SPEED},
};
