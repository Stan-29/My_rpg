/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** music_tab
*/
#include "music/music.h"

#include "scene/tabs/scene_tabs.h"

#include <stddef.h>

const music_tab_t music_menu_tab[] = {
    {MUSIC_MENU, "./ressource/musics/music.wav", MUSIC_VOLUME},
    {0, NULL, 0}
};

const music_tab_t music_save_tab[] = {
    {0, NULL, 0}
};

const music_tab_t music_settings_tab[] = {
    {0, NULL, 0}
};

const music_tab_t music_game_tab[] = {
    {MUSIC_GAME, "./ressource/musics/music.wav", MUSIC_VOLUME},
    {0, NULL, 0}
};

const music_tab_t music_pause_tab[] = {
    {0, NULL, 0}
};

const music_tab_t music_inventory_tab[] = {
    {0, NULL, 0}
};
