/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** text_tab
*/
#include "text/text.h"

#include <SFML/Graphics/Color.h>

#include "scene/tabs/scene_tabs.h"

#include <stddef.h>

const text_tab_t text_menu_tab[] = {
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_save_tab[] = {
    {FONT_PATH,
        "Save 1", 65, &sfBlack, {485, 400}},
    {FONT_PATH,
        "Chapter : -", 40, &sfBlack, {440, 500}},
    {FONT_PATH,
        "Level : -", 40, &sfBlack, {440, 570}},
    {FONT_PATH,
        "Coins : -", 40, &sfBlack, {440, 640}},
    {FONT_PATH,
        "Time : -", 40, &sfBlack, {440, 710}},
    {FONT_PATH,
        "Save 2", 65, &sfBlack, {875, 400}},
    {FONT_PATH,
        "Chapter : -", 40, &sfBlack, {830, 500}},
    {FONT_PATH,
        "Level : -", 40, &sfBlack, {830, 570}},
    {FONT_PATH,
        "Coins : -", 40, &sfBlack, {830, 640}},
    {FONT_PATH,
        "Time : -", 40, &sfBlack, {830, 710}},
    {FONT_PATH,
        "Save 3", 65, &sfBlack, {1265, 400}},
    {FONT_PATH,
        "Chapter : -", 40, &sfBlack, {1220, 500}},
    {FONT_PATH,
        "Level : -", 40, &sfBlack, {1220, 570}},
    {FONT_PATH,
        "Coins : -", 40, &sfBlack, {1220, 640}},
    {FONT_PATH,
        "Time : -", 40, &sfBlack, {1220, 710}},
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_settings_tab[] = {
    {FONT_PATH,
        "--Settings--", 80, &sfBlack, {775, 220}},
    {FONT_PATH,
        "Windowed", 50, &sfBlack, {660, 400}},
    {FONT_PATH,
        "Full screen", 50, &sfBlack, {1100, 400}},
    {FONT_PATH,
        "Music volume", 40, &sfBlack, {850, 530}},
    {FONT_PATH,
        "Sounds volume", 40, &sfBlack, {850, 670}},
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_game_tab[] = {
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_pause_tab[] = {
    {FONT_PATH,
        "Pause Menu", 80, &sfBlack, {780, 220}},
    {FONT_PATH,
        "Menu", 50, &sfBlack, {700, 400}},
    {FONT_PATH,
        "Settings", 50, &sfBlack, {1140, 400}},
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_inventory_tab[] = {
    {FONT_PATH,
        "Inventory", 80, &sfBlack, {800, 220}},
    {NULL, NULL, 0, NULL, {0, 0}}
};
