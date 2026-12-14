/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save header
*/

#ifndef SAVE_H_
    #define SAVE_H_

    #include "player/player.h"

    #define SAVE_COUNT 3
    #define MAX_SAVE_INFOS 4
    #define SAVE_BUFFER_SIZE 1024
    #define SAVE_SEPARATOR " : "
    #define SAVE_MISSING_VALUE " : -"

    #define PLAYER_SPAWN_COL 26
    #define PLAYER_SPAWN_ROW 26
    #define STARTING_CHAPTER 1

typedef struct progress_save_s {
    unsigned int chapter;
    unsigned int play_time;
} progress_save_t;

typedef struct save_s {
    player_save_t player;
    progress_save_t progress;
    unsigned int map;
} save_t;

extern const save_t default_save;

extern const char *save_path_tab[];
extern const char *const save_preview_keys[];

const char *save_find_line(const char *buffer, const char *key);
char *save_read_file(const char *save_path);
void save_load(save_t *save, const char *buffer);
void save_set_default(save_t *save);
unsigned int save_write(unsigned int slot, const save_t *save);

#endif
