/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_player_basics
*/
#include <criterion/criterion.h>

#include "defines.h"

#include "save/save.h"

#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/View.h>

Test(player_create, basic_create)
{
    player_t *player = player_create(&default_save.player);

    cr_assert(player != NULL);
    cr_assert(player->move.facing == DIR_DOWN);
    cr_assert(player->state.state == STATE_IDLE);
    player_destroy(player);
}

Test(player_destroy, destroy_null_player)
{
    cr_assert_null(player_destroy(NULL));
}

Test(player_draw, draw_null_window)
{
    player_t *player = player_create(&default_save.player);

    player_draw(player, NULL);
    cr_assert(player != NULL);
    player_destroy(player);
}

Test(player_draw, draw_null_player)
{
    player_draw(NULL, NULL);
}

Test(player_create, null_data)
{
    cr_assert(player_create(NULL) == NULL);
}

Test(player_create, girl_skin_is_kept)
{
    player_save_t data = default_save.player;
    player_t *player = NULL;

    data.skin = SKIN_GIRL;
    player = player_create(&data);
    cr_assert(player != NULL);
    cr_assert_eq(player->skin.current_skin, SKIN_GIRL);
    player_destroy(player);
}

Test(player_select_skin, skin_without_texture_falls_back_to_boy)
{
    player_t *player = player_create(&default_save.player);
    player_skin_t skin = {0};

    skin.textures[SKIN_BOY] = player->skin.textures[SKIN_BOY];
    cr_assert(player_select_skin(&skin, SKIN_GIRL) == OK);
    cr_assert_eq(skin.current_skin, SKIN_BOY);
    player_destroy(player);
}

Test(player_select_skin, no_texture_at_all)
{
    player_skin_t skin = {0};

    cr_assert(player_select_skin(&skin, SKIN_GIRL) == ERROR);
    cr_assert_eq(skin.current_skin, SKIN_BOY);
}

Test(player_create, skin_out_of_bounds_falls_back_to_boy)
{
    player_save_t data = default_save.player;
    player_t *player = NULL;

    data.skin = (skin_id_t)42;
    player = player_create(&data);
    cr_assert(player != NULL);
    cr_assert_eq(player->skin.current_skin, SKIN_BOY);
    player_destroy(player);
}
