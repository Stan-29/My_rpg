/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_player_pos
*/
#include <criterion/criterion.h>

#include "save/save.h"

#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/Sprite.h>
#include <SFML/System/Vector2.h>

Test(player_update_pos, moves_player_and_sprite)
{
    player_t *player = player_create(&default_save.player);
    sfVector2f pos = {42, 24};
    sfVector2f sprite_pos = {0};

    player_update_pos(player, &pos);
    sprite_pos = sfSprite_getPosition(player->anim.sprite);
    cr_assert_float_eq(player_get_pos(player).x, 42, 0.01);
    cr_assert_float_eq(player_get_pos(player).y, 24, 0.01);
    cr_assert_float_eq(sprite_pos.x, 42, 0.01);
    cr_assert_float_eq(sprite_pos.y, 24, 0.01);
    player_destroy(player);
}

Test(player_update_pos, update_pos_on_null)
{
    player_t *player = player_create(&default_save.player);
    sfVector2f start = player_get_pos(player);

    player_update_pos(NULL, &start);
    player_update_pos(player, NULL);
    cr_assert_float_eq(player_get_pos(player).x, start.x, 0.01);
    cr_assert_float_eq(player_get_pos(player).y, start.y, 0.01);
    player_destroy(player);
}
