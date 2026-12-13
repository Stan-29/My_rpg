/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save_tab
*/
#include "save/save.h"
#include "save/save_internal.h" // IWYU pragma: keep
#include "map/map.h"
#include "player/player.h"

#include <stddef.h>

const char *save_path_tab[SAVE_COUNT] = {
    "./saves/save1.data",
    "./saves/save2.data",
    "./saves/save3.data"
};

const char *const save_preview_keys[MAX_SAVE_INFOS] = {
    "Chapter",
    "Level",
    "Coins",
    "Time"
};

const save_t default_save = {
    .player.pos.x = TILE_TO_WORLD_X(PLAYER_SPAWN_COL, PLAYER_SPAWN_ROW),
    .player.pos.y = TILE_TO_WORLD_Y(PLAYER_SPAWN_COL, PLAYER_SPAWN_ROW)
        + TILE_H / 2.0f,
    .player.facing = DIR_DOWN,
    .player.skin = SKIN_BOY,
    .progress.chapter = STARTING_CHAPTER,
    .map = STARTING_MAP
};

const save_field_t save_field_tab[] = {
    {"Map", offsetof(save_t, map), SAVE_TYPE_UINT},
    {"Chapter", offsetof(save_t, progress.chapter), SAVE_TYPE_UINT},
    {"Time", offsetof(save_t, progress.play_time), SAVE_TYPE_UINT},
    {"Pos x", offsetof(save_t, player.pos.x), SAVE_TYPE_FLOAT},
    {"Pos y", offsetof(save_t, player.pos.y), SAVE_TYPE_FLOAT},
    {"Facing", offsetof(save_t, player.facing), SAVE_TYPE_UINT},
    {"Skin", offsetof(save_t, player.skin), SAVE_TYPE_UINT},
    {"Coins", offsetof(save_t, player.coins), SAVE_TYPE_UINT},
    {"Hp", offsetof(save_t, player.stats[STAT_HP]), SAVE_TYPE_INT},
    {"Hp max", offsetof(save_t, player.stats[STAT_HP_MAX]), SAVE_TYPE_INT},
    {"Xp", offsetof(save_t, player.stats[STAT_XP]), SAVE_TYPE_INT},
    {"Level", offsetof(save_t, player.stats[STAT_LEVEL]), SAVE_TYPE_INT},
    {"Attack", offsetof(save_t, player.stats[STAT_ATTACK]), SAVE_TYPE_INT},
    {"Defense", offsetof(save_t, player.stats[STAT_DEFENSE]), SAVE_TYPE_INT},
    {"Speed", offsetof(save_t, player.stats[STAT_SPEED]), SAVE_TYPE_INT},
    {NULL, 0, 0}
};

const save_type_tab_t save_type_tab[SAVE_TYPE_COUNT] = {
    [SAVE_TYPE_UINT] = {&save_write_uint, &save_load_uint},
    [SAVE_TYPE_INT] = {&save_write_int, &save_load_int},
    [SAVE_TYPE_FLOAT] = {&save_write_float, &save_load_float}
};
