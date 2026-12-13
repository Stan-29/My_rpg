/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_save_player
*/
#include <criterion/criterion.h>

#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep
#include "save/save.h"

Test(player_fill_save, basic_fill)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = {0};

    player->stats.values[STAT_XP] = 77;
    player_fill_save(player, &data);
    cr_assert_eq(data.stats[STAT_XP], 77);
    cr_assert_eq(data.facing, DIR_DOWN);
    cr_assert_eq(data.skin, SKIN_BOY);
    player_destroy(player);
}

Test(player_fill_save, fill_skin_and_coins)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = {0};

    player_set_skin(player, SKIN_GIRL);
    player->inventory.coins = 123;
    player_fill_save(player, &data);
    cr_assert_eq(data.skin, SKIN_GIRL);
    cr_assert_eq(data.coins, 123);
    player_destroy(player);
}

Test(player_load_save, load_skin_and_coins)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = default_save.player;

    data.skin = SKIN_GIRL;
    data.coins = 42;
    player_load_save(player, &data);
    cr_assert_eq(player->skin.current_skin, SKIN_GIRL);
    cr_assert_eq(player->inventory.coins, 42);
    player_destroy(player);
}

Test(player_load_save, invalid_skin_falls_back_to_boy)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = default_save.player;

    player_set_skin(player, SKIN_GIRL);
    data.skin = SKIN_COUNT;
    player_load_save(player, &data);
    cr_assert_eq(player->skin.current_skin, SKIN_BOY);
    player_destroy(player);
}

Test(player_fill_save, fill_on_null)
{
    player_t *player = player_create(&default_save.player);

    player_fill_save(NULL, NULL);
    player_fill_save(player, NULL);
    player_load_save(NULL, NULL);
    player_load_save(player, NULL);
    cr_assert(player != NULL);
    player_destroy(player);
}

Test(player_load_save, stats_below_min)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = default_save.player;

    data.stats[STAT_HP_MAX] = -50;
    data.stats[STAT_LEVEL] = -50;
    data.stats[STAT_SPEED] = -50;
    player_load_save(player, &data);
    cr_assert_eq(player_get_stat(player, STAT_HP_MAX), 1);
    cr_assert_eq(player_get_stat(player, STAT_LEVEL), 1);
    cr_assert_eq(player_get_stat(player, STAT_SPEED), 1);
    player_destroy(player);
}

Test(player_load_save, stats_above_max)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = default_save.player;

    data.stats[STAT_XP] = 100000;
    data.stats[STAT_LEVEL] = 100;
    data.stats[STAT_SPEED] = 100000;
    player_load_save(player, &data);
    cr_assert_eq(player_get_stat(player, STAT_XP), 9999);
    cr_assert_eq(player_get_stat(player, STAT_LEVEL), 99);
    cr_assert_eq(player_get_stat(player, STAT_SPEED), PLAYER_SPEED * 3);
    player_destroy(player);
}

Test(player_load_save, hp_capped_to_hp_max)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = default_save.player;

    data.stats[STAT_HP] = 500;
    data.stats[STAT_HP_MAX] = 200;
    player_load_save(player, &data);
    cr_assert_eq(player_get_stat(player, STAT_HP), 200);
    cr_assert_eq(player_get_stat(player, STAT_HP_MAX), 200);
    player_destroy(player);
}

Test(player_load_save, invalid_facing)
{
    player_t *player = player_create(&default_save.player);
    player_save_t data = default_save.player;

    data.facing = DIR_COUNT;
    player_load_save(player, &data);
    cr_assert_eq(player->move.facing, DIR_DOWN);
    player_destroy(player);
}
