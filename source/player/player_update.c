/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_update
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/System/Vector2.h>
#include <SFML/Graphics/Sprite.h>

void player_update_dir(player_t *player, sfVector2f *dir)
{
    if (!player || !dir)
        return;
    player->move.movement.x += dir->x;
    player->move.movement.y += dir->y;
}

void player_update_pos(player_t *player, sfVector2f *new_pos)
{
    if (!player || !new_pos)
        return;
    player->move.pos.x = new_pos->x;
    player->move.pos.y = new_pos->y;
    sfSprite_setPosition(player->anim.sprite, *new_pos);
}
