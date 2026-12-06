/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** state_tab
*/
#include "player/player_internal.h"

const state_tab_t state_tab[] = {
    [STATE_IDLE] = {STATE_IDLE * DIR_COUNT, 5, ANIM_DELAY_IDLE,
        0, false, STATE_IDLE},
    [STATE_WALKING] = {STATE_WALKING * DIR_COUNT, 5, ANIM_DELAY_WALK,
        PLAYER_SPEED, false, STATE_WALKING},
    [STATE_RUNNING] = {STATE_RUNNING * DIR_COUNT, 5, ANIM_DELAY_RUN,
        PLAYER_SPEED * 2, false, STATE_RUNNING},
    [STATE_ATTACKING] = {STATE_ATTACKING * DIR_COUNT, 5, ANIM_DELAY_ATTACK,
        0, true, STATE_IDLE},
};
