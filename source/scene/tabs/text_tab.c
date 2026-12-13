/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** text_tab
*/
#include "text/text.h"

#include <SFML/Graphics/Color.h>

#include <stddef.h>

const text_tab_t text_menu_tab[] = {
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_save_tab[] = {
    {"ressource/fonts/vel/vel.ttf",
        "Save 1", 65, &sfBlack, {485, 400}},
    {"ressource/fonts/vel/vel.ttf",
        "Chapter : -", 40, &sfBlack, {440, 500}},
    {"ressource/fonts/vel/vel.ttf",
        "Level : -", 40, &sfBlack, {440, 570}},
    {"ressource/fonts/vel/vel.ttf",
        "Coins : -", 40, &sfBlack, {440, 640}},
    {"ressource/fonts/vel/vel.ttf",
        "Time : -", 40, &sfBlack, {440, 710}},
    {"ressource/fonts/vel/vel.ttf",
        "Save 2", 65, &sfBlack, {875, 400}},
    {"ressource/fonts/vel/vel.ttf",
        "Chapter : -", 40, &sfBlack, {830, 500}},
    {"ressource/fonts/vel/vel.ttf",
        "Level : -", 40, &sfBlack, {830, 570}},
    {"ressource/fonts/vel/vel.ttf",
        "Coins : -", 40, &sfBlack, {830, 640}},
    {"ressource/fonts/vel/vel.ttf",
        "Time : -", 40, &sfBlack, {830, 710}},
    {"ressource/fonts/vel/vel.ttf",
        "Save 3", 65, &sfBlack, {1265, 400}},
    {"ressource/fonts/vel/vel.ttf",
        "Chapter : -", 40, &sfBlack, {1220, 500}},
    {"ressource/fonts/vel/vel.ttf",
        "Level : -", 40, &sfBlack, {1220, 570}},
    {"ressource/fonts/vel/vel.ttf",
        "Coins : -", 40, &sfBlack, {1220, 640}},
    {"ressource/fonts/vel/vel.ttf",
        "Time : -", 40, &sfBlack, {1220, 710}},
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_settings_tab[] = {
    {"ressource/fonts/vel/vel.ttf",
        "--Settings--", 80, &sfBlack, {775, 220}},
    {"ressource/fonts/vel/vel.ttf",
        "Windowed", 50, &sfBlack, {660, 400}},
    {"ressource/fonts/vel/vel.ttf",
        "Full screen", 50, &sfBlack, {1100, 400}},
    {"ressource/fonts/vel/vel.ttf",
        "Music volume", 40, &sfBlack, {850, 530}},
    {"ressource/fonts/vel/vel.ttf",
        "Sounds volume", 40, &sfBlack, {850, 670}},
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_game_tab[] = {
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_pause_tab[] = {
    {"ressource/fonts/vel/vel.ttf",
        "Pause Menu", 80, &sfBlack, {780, 220}},
    {"ressource/fonts/vel/vel.ttf",
        "Menu", 50, &sfBlack, {700, 400}},
    {"ressource/fonts/vel/vel.ttf",
        "Settings", 50, &sfBlack, {1140, 400}},
    {NULL, NULL, 0, NULL, {0, 0}}
};

const text_tab_t text_inventory_tab[] = {
    {"ressource/fonts/vel/vel.ttf",
        "Inventory", 80, &sfBlack, {800, 220}},
    {NULL, NULL, 0, NULL, {0, 0}}
};
