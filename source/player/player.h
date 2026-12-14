/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player header
*/

#ifndef PLAYER_H_
    #define PLAYER_H_

    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Vector2.h>

    #define PLAYER_SPAWN_COL 26
    #define PLAYER_SPAWN_ROW 26

typedef struct map_s map_t;

typedef enum skin_id_e {
    SKIN_BOY = 0,
    SKIN_GIRL,
    SKIN_COUNT
} skin_id_t;

typedef enum stat_id_e {
    STAT_HP = 0,
    STAT_HP_MAX,
    STAT_XP,
    STAT_LEVEL,
    STAT_ATTACK,
    STAT_DEFENSE,
    STAT_SPEED,
    STAT_COUNT
} stat_id_t;

typedef enum dir_id_e {
    DIR_DOWN = 0,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_UP,
    DIR_COUNT
} dir_id_t;

typedef struct player_save_s {
    sfVector2f pos;
    unsigned int facing;
    skin_id_t skin;
    unsigned int coins;
    int stats[STAT_COUNT];
} player_save_t;

typedef struct player_s player_t;

player_t *player_create(const player_save_t *data);
void *player_destroy(player_t *player);
void player_draw(player_t *player, sfRenderWindow *window);

void player_fill_save(player_t *player, player_save_t *data);
void player_load_save(player_t *player, const player_save_t *data);

void player_stats_set_base(int player_stats[]);

void player_set_skin(player_t *player, skin_id_t skin);
void player_set_next_skin(player_t *player);

void player_update(player_t *player, map_t *map, float dt);
void player_update_pos(player_t *player, sfVector2f *new_pos);
void player_update_dir(player_t *player, sfVector2f *dir);
void player_set_run(player_t *player);
void player_set_attack(player_t *player);
void player_reset_inputs(player_t *player);

sfVector2f player_get_pos(player_t *player);
sfVector2f player_get_movement(player_t *player);
int player_get_stat(player_t *player, stat_id_t stat);

#endif
