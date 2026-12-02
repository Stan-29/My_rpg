/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_update
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>

void player_set_run(player_t *player, bool running_state)
{
    if (!player)
        return;
    player->state.run = running_state;
}

void player_reset_inputs(player_t *player)
{
    if (!player)
        return;
    player->move.movement = (sfVector2f){0, 0};
    player->state.run = false;
}
