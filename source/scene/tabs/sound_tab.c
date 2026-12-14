/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** sound_tab
*/
#include "sound/sound.h"

#include "scene/tabs/scene_tabs.h"

#include <stddef.h>

const sound_tab_t sound_menu_tab[] = {
    {SOUND_CLICK, "./ressource/sounds/click.wav", UI_SOUND_VOLUME, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_save_tab[] = {
    {SOUND_CLICK, "./ressource/sounds/click.wav", UI_SOUND_VOLUME, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_settings_tab[] = {
    {SOUND_CLICK, "./ressource/sounds/click.wav", UI_SOUND_VOLUME, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_game_tab[] = {
    {SOUND_CLICK, "./ressource/sounds/click.wav", UI_SOUND_VOLUME, true},
    {SOUND_STEP_GRASS, "./ressource/sounds/footsteps/step_grass.ogg",
        STEP_SOUND_VOLUME, false},
    {SOUND_STEP_PATH, "./ressource/sounds/footsteps/step_path.ogg",
        STEP_SOUND_VOLUME, false},
    {SOUND_STEP_SAND, "./ressource/sounds/footsteps/step_sand.ogg",
        STEP_SOUND_VOLUME, false},
    {SOUND_STEP_COBBLE, "./ressource/sounds/footsteps/step_cobble.ogg",
        STEP_SOUND_VOLUME, false},
    {SOUND_STEP_FOREST, "./ressource/sounds/footsteps/step_forest.ogg",
        STEP_SOUND_VOLUME, false},
    {SOUND_STEP_FLOWERS, "./ressource/sounds/footsteps/step_flowers.ogg",
        STEP_SOUND_VOLUME, false},
    {SOUND_TP, "./ressource/sounds/tp/tp.ogg", UI_SOUND_VOLUME, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_pause_tab[] = {
    {SOUND_CLICK, "./ressource/sounds/click.wav", UI_SOUND_VOLUME, true},
    {SOUND_NONE, NULL, 0, false}
};

const sound_tab_t sound_inventory_tab[] = {
    {SOUND_NONE, NULL, 0, false}
};
