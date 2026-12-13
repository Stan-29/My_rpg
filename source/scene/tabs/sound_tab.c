/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** sound_tab
*/
#include "sound/sound.h"

#include <stddef.h>

const sound_tab_t sound_menu_tab[] = {
    {SOUND_CLICK, "ressource/sounds/click.wav", 50, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_save_tab[] = {
    {SOUND_CLICK, "ressource/sounds/click.wav", 50, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_settings_tab[] = {
    {SOUND_CLICK, "ressource/sounds/click.wav", 50, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_game_tab[] = {
    {SOUND_CLICK, "ressource/sounds/click.wav", 50, true},
    {SOUND_STEP_GRASS, "ressource/sounds/footsteps/step_grass.ogg",
        30, false},
    {SOUND_STEP_PATH, "ressource/sounds/footsteps/step_path.ogg",
        30, false},
    {SOUND_STEP_SAND, "ressource/sounds/footsteps/step_sand.ogg",
        30, false},
    {SOUND_STEP_COBBLE, "ressource/sounds/footsteps/step_cobble.ogg",
        30, false},
    {SOUND_STEP_FOREST, "ressource/sounds/footsteps/step_forest.ogg",
        30, false},
    {SOUND_STEP_FLOWERS, "ressource/sounds/footsteps/step_flowers.ogg",
        30, false},
    {SOUND_TP, "ressource/sounds/tp/tp.ogg", 50, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_pause_tab[] = {
    {SOUND_CLICK, "ressource/sounds/click.wav", 50, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_inventory_tab[] = {
    {SOUND_NONE, NULL, 0, false}
};
