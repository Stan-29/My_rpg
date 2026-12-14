/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_save_load
*/
#include <criterion/criterion.h>

#include "defines.h"

#include "player/player.h"
#include "save/save.h"
#include "save/save_internal.h" // IWYU pragma: keep

Test(save_read_number, basic_read)
{
    int number = 0;

    cr_assert(save_read_number(&number, "123456789") == OK);
    cr_assert_eq(number, 123456789);
}

Test(save_read_number, negative_ending_with_newline)
{
    int number = 0;

    cr_assert(save_read_number(&number, "-42\nHp : 3") == OK);
    cr_assert_eq(number, -42);
}

Test(save_read_number, too_many_digits)
{
    int number = 0;

    cr_assert(save_read_number(&number, "1234567890") == ERROR);
}

Test(save_read_number, invalid_chars)
{
    int number = 0;

    cr_assert(save_read_number(&number, "12abc") == ERROR);
    cr_assert(save_read_number(&number, "abc") == ERROR);
    cr_assert(save_read_number(&number, "-") == ERROR);
    cr_assert(save_read_number(&number, "") == ERROR);
}

Test(save_set_default, stats_come_from_stat_tab)
{
    save_t save = {0};

    save_set_default(&save);
    cr_assert_eq(save.player.stats[STAT_HP], 100);
    cr_assert_eq(save.player.stats[STAT_LEVEL], 1);
}

Test(save_set_default, null_save)
{
    save_t *save = NULL;

    save_set_default(save);
    cr_assert(save == NULL);
}

Test(save_load, null_buffer_gives_default_save)
{
    save_t save = {0};

    save.map = 99;
    save_load(&save, NULL);
    cr_assert_eq(save.map, default_save.map);
    cr_assert_eq(save.player.facing, DIR_DOWN);
    cr_assert_eq(save.player.stats[STAT_HP], 100);
    cr_assert_eq(save.player.stats[STAT_LEVEL], 1);
}

Test(save_load, valid_buffer)
{
    save_t save = {0};

    save_load(&save, "Map : 2\nPos x : 300\nHp : 50\nFacing : 1\n");
    cr_assert_eq(save.map, 2);
    cr_assert_float_eq(save.player.pos.x, 300, 0.01);
    cr_assert_eq(save.player.facing, 1);
    cr_assert_eq(save.player.stats[STAT_HP], 50);
    cr_assert_eq(save.player.stats[STAT_ATTACK], 10);
}

Test(save_load, progress_skin_and_coins)
{
    save_t save = {0};

    save_load(&save, "Chapter : 3\nTime : 3600\nSkin : 1\nCoins : 250\n");
    cr_assert_eq(save.progress.chapter, 3);
    cr_assert_eq(save.progress.play_time, 3600);
    cr_assert_eq(save.player.skin, SKIN_GIRL);
    cr_assert_eq(save.player.coins, 250);
}

Test(save_load, default_progress)
{
    save_t save = {0};

    save_load(&save, NULL);
    cr_assert_eq(default_save.progress.chapter, STARTING_CHAPTER);
    cr_assert_eq(save.progress.chapter, 1);
    cr_assert_eq(save.progress.play_time, 0);
    cr_assert_eq(save.player.coins, 0);
}

Test(save_load, invalid_values_keep_defaults)
{
    save_t save = {0};

    save_load(&save, "Map : -1\nPos x : 1.5\nHp : abc\n");
    cr_assert_eq(save.map, default_save.map);
    cr_assert_float_eq(save.player.pos.x, default_save.player.pos.x, 0.01);
    cr_assert_eq(save.player.stats[STAT_HP], 100);
}

Test(save_load, load_on_null)
{
    save_load(NULL, "Map : 1\n");
}

Test(save_read_file, missing_file)
{
    cr_assert(save_read_file("./saves/tests_missing.data") == NULL);
}
