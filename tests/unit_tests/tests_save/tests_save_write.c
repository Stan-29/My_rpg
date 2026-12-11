/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_save_write
*/
#include <criterion/criterion.h>

#include "defines.h"

#include "player/player.h"
#include "save/save.h"
#include "save/save_internal.h" // IWYU pragma: keep

#include <sys/stat.h>
#include <unistd.h>

Test(save_write, write_on_invalid_params)
{
    cr_assert(save_write(SAVE_COUNT, &default_save) == ERROR);
    cr_assert(save_write(0, NULL) == ERROR);
}

Test(save_write, unopenable_file)
{
    unsigned int ret = OK;

    save_path_tab[0] = "./saves/tests_write_dir.data";
    cr_assert(mkdir(save_path_tab[0], 0755) == 0);
    ret = save_write(0, &default_save);
    rmdir(save_path_tab[0]);
    cr_assert(ret == ERROR);
}

Test(save_write, written_save_can_be_loaded)
{
    save_t save = default_save;
    save_t loaded = {0};
    char *buffer = NULL;

    save_path_tab[0] = "./saves/tests_write_ok.data";
    save.map = 2;
    save.player.pos = (sfVector2f){640, 360};
    save.player.stats[STAT_HP] = -5;
    cr_assert(save_write(0, &save) == OK);
    buffer = save_read_file(save_path_tab[0]);
    unlink(save_path_tab[0]);
    save_load(&loaded, buffer);
    cr_assert_eq(loaded.map, 2);
    cr_assert_float_eq(loaded.player.pos.y, 360, 0.01);
    cr_assert_eq(loaded.player.stats[STAT_HP], -5);
}

Test(save_write_number, negative_number)
{
    int fds[2] = {0};
    char str[8] = {0};

    cr_assert(pipe(fds) == 0);
    cr_assert(save_write_number(fds[1], -1234) == OK);
    close(fds[1]);
    read(fds[0], str, sizeof(str) - 1);
    close(fds[0]);
    cr_assert_str_eq(str, "-1234");
}

Test(save_write_number, write_on_invalid_fd)
{
    cr_assert(save_write_number(-1, 7) == ERROR);
    cr_assert(save_write_number(-1, 42) == ERROR);
    cr_assert(save_write_number(-1, -7) == ERROR);
}
