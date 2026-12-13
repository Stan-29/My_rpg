/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_player_skin
*/
#include <criterion/criterion.h>

#include "save/save.h"

#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/Sprite.h>

Test(player_set_skin, basic_set_skin)
{
    player_t *player = player_create(&default_save.player);

    player_set_skin(player, SKIN_GIRL);
    cr_assert_eq(player->skin.current_skin, SKIN_GIRL);
    cr_assert(sfSprite_getTexture(player->anim.sprite)
        == player->skin.textures[SKIN_GIRL]);
    player_destroy(player);
}

Test(player_set_skin, out_of_bounds_falls_back_to_boy)
{
    player_t *player = player_create(&default_save.player);

    player_set_skin(player, SKIN_GIRL);
    player_set_skin(player, SKIN_COUNT);
    cr_assert_eq(player->skin.current_skin, SKIN_BOY);
    cr_assert(sfSprite_getTexture(player->anim.sprite)
        == player->skin.textures[SKIN_BOY]);
    player_destroy(player);
}

Test(player_set_skin, set_skin_on_null)
{
    player_set_skin(NULL, SKIN_GIRL);
}

Test(player_set_next_skin, boy_to_girl)
{
    player_t *player = player_create(&default_save.player);

    player_set_next_skin(player);
    cr_assert_eq(player->skin.current_skin, SKIN_GIRL);
    cr_assert(sfSprite_getTexture(player->anim.sprite)
        == player->skin.textures[SKIN_GIRL]);
    player_destroy(player);
}

Test(player_set_next_skin, girl_back_to_boy)
{
    player_t *player = player_create(&default_save.player);

    player_set_next_skin(player);
    player_set_next_skin(player);
    cr_assert_eq(player->skin.current_skin, SKIN_BOY);
    cr_assert(sfSprite_getTexture(player->anim.sprite)
        == player->skin.textures[SKIN_BOY]);
    player_destroy(player);
}

Test(player_set_next_skin, set_next_skin_on_null)
{
    player_set_next_skin(NULL);
}
