/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_sound_basics
*/
#include <criterion/criterion.h>

#include "sound/sound.h"
#include "sound/sound_internal.h" // IWYU pragma: keep
#include "scene/scene_internal.h"

Test(sound_create, basic_create)
{
    sound_t *sound = sound_create(&sound_menu_tab[0]);

    cr_assert(sound != NULL);
    cr_assert(sound->id == SOUND_CLICK);
    sound_destroy(sound);
}

Test(sound_create, create_on_null)
{
    sound_t *sound = sound_create(NULL);

    cr_assert(sound == NULL);
    sound_destroy(sound);
}

Test(sound_create, create_with_wrong_path)
{
    sound_tab_t infos = {0, "nope.wav", 50};
    sound_t *sound = sound_create(&infos);

    cr_assert(sound == NULL);
}

Test(sound_create, create_with_null_path)
{
    sound_tab_t infos = {0, NULL, 50};
    sound_t *sound = sound_create(&infos);

    cr_assert(sound == NULL);
}

Test(sound_destroy, basic_destroy)
{
    sound_t *sound = sound_create(&sound_menu_tab[0]);

    cr_assert(sound_destroy(sound) == NULL);
}

Test(sound_destroy, destroy_on_null)
{
    sound_t *sound = NULL;

    cr_assert(sound_destroy(sound) == NULL);
}

Test(sound_play, basic_play)
{
    sound_t *sound = sound_create(&sound_menu_tab[0]);

    sound_play(sound);
    cr_assert(sound != NULL);
    sound_destroy(sound);
}

Test(sound_play, second_play_keeps_playing)
{
    sound_t *sound = sound_create(&sound_game_tab[1]);

    sound_play(sound);
    sound_play(sound);
    cr_assert(sfSound_getStatus(sound->sound) == sfPlaying);
    sound_destroy(sound);
}

Test(sound_play, resetable_sound_plays)
{
    sound_t *sound = sound_create(&sound_menu_tab[0]);

    sound_play(sound);
    cr_assert(sfSound_getStatus(sound->sound) == sfPlaying);
    sound_destroy(sound);
}

Test(sound_create, resetable_is_copied)
{
    sound_t *click = sound_create(&sound_game_tab[0]);
    sound_t *step = sound_create(&sound_game_tab[1]);

    cr_assert(click->resetable == true);
    cr_assert(step->resetable == false);
    sound_destroy(click);
    sound_destroy(step);
}

Test(sound_play, stopped_sound_plays_again)
{
    sound_t *sound = sound_create(&sound_game_tab[1]);

    sound_play(sound);
    sfSound_stop(sound->sound);
    sound_play(sound);
    cr_assert(sfSound_getStatus(sound->sound) == sfPlaying);
    sound_destroy(sound);
}

Test(sound_create, step_sound_loads)
{
    sound_t *sound = sound_create(&sound_game_tab[1]);

    cr_assert(sound != NULL);
    cr_assert(sound_get_id(sound) == SOUND_STEP_GRASS);
    sound_destroy(sound);
}

Test(sound_create, tp_sound_loads)
{
    sound_t *sound = sound_create(&sound_game_tab[7]);

    cr_assert(sound != NULL);
    cr_assert(sound_get_id(sound) == SOUND_TP);
    sound_destroy(sound);
}

Test(sound_play, play_on_null)
{
    sound_t *sound = NULL;

    sound_play(sound);
    cr_assert(sound == NULL);
}

Test(sound_change_volume, basic_change_volume)
{
    sound_t *sound = sound_create(&sound_menu_tab[0]);

    sound_change_volume(sound, 1);
    cr_assert(sound != NULL);
    sound_destroy(sound);
}

Test(sound_change_volume, change_volume_on_null)
{
    sound_t *sound = NULL;

    sound_change_volume(sound, 1);
    cr_assert(sound == NULL);
}

Test(sound_get_id, basic_get_id)
{
    sound_t *sound = sound_create(&sound_menu_tab[0]);

    cr_assert(sound_get_id(sound) == SOUND_CLICK);
    sound_destroy(sound);
}

Test(sound_get_id, get_id_on_null)
{
    sound_t *sound = NULL;

    cr_assert(sound_get_id(sound) == 0);
}
