/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_update
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>

static void player_request_state(player_t *player, state_id_t state)
{
    if (state_tab[player->state.requested].needs_finishing)
        return;
    player->state.requested = state;
}

void player_set_run(player_t *player)
{
    if (!player)
        return;
    player_request_state(player, STATE_RUNNING);
}

void player_set_attack(player_t *player)
{
    if (!player)
        return;
    player_request_state(player, STATE_ATTACKING);
}

void player_reset_inputs(player_t *player)
{
    if (!player)
        return;
    player->move.movement = (sfVector2f){0, 0};
    player->state.requested = STATE_IDLE;
}
