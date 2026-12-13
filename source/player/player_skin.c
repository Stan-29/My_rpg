/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_skin
*/
#include "defines.h"

#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/Sprite.h>

#include <stddef.h>

unsigned int player_select_skin(player_skin_t *skin, skin_id_t wanted)
{
    skin->current_skin = wanted;
    if ((unsigned int)wanted >= SKIN_COUNT || skin->textures[wanted] == NULL)
        skin->current_skin = SKIN_BOY;
    if (skin->textures[skin->current_skin] == NULL)
        return ERROR;
    return OK;
}

void player_set_skin(player_t *player, skin_id_t skin)
{
    if (!player)
        return;
    if (player_select_skin(&player->skin, skin) == ERROR)
        return;
    sfSprite_setTexture(player->anim.sprite,
        player->skin.textures[player->skin.current_skin], sfFalse);
}

void player_set_next_skin(player_t *player)
{
    if (!player)
        return;
    player_set_skin(player, (player->skin.current_skin + 1) % SKIN_COUNT);
}
