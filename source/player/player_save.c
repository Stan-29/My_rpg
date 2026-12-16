/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_save
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep
#include "maths/maths.h"

#include <SFML/System/Vector2.h>

void player_fill_save(player_t *player, player_save_t *data)
{
    if (!player || !data)
        return;
    data->pos = player->move.pos;
    data->facing = player->move.facing;
    data->skin = player->skin.current_skin;
    data->coins = player->inventory.coins;
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT; stat_id++) {
        data->stats[stat_id] = player->stats.values[stat_id];
    }
}

static void player_load_stats(player_t *player, const player_save_t *data)
{
    for (unsigned int stat_id = 0; stat_id < STAT_COUNT; stat_id++) {
        player->stats.values[stat_id] = clamp_value(data->stats[stat_id],
            stat_tab[stat_id].min, stat_tab[stat_id].max);
    }
    if (player->stats.values[STAT_HP] > player->stats.values[STAT_HP_MAX])
        player->stats.values[STAT_HP] = player->stats.values[STAT_HP_MAX];
}

void player_load_save(player_t *player, const player_save_t *data)
{
    sfVector2f pos = {0};

    if (!player || !data)
        return;
    pos = data->pos;
    player_update_pos(player, &pos);
    player_load_stats(player, data);
    player_set_skin(player, data->skin);
    player->inventory.coins = data->coins;
    if (data->facing >= DIR_COUNT)
        return;
    player->move.facing = data->facing;
    player->move.prev_facing = data->facing;
}
